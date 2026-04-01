# Design Twitter/X News Feed

**Frequently Asked at:** Meta (Facebook), Amazon, Google, Twitter, Microsoft

## 📊 Visual Flowchart

![Design Twitter/X News Feed Flowchart](./images/twitter_design_flowchart.png)

---

## 1. Requirements Clarification

### Functional
- Users can post tweets (text, images, videos).
- Users can follow other users.
- Users see a personalized **News Feed** of tweets from people they follow, sorted by relevance/time.
- Users can like, retweet, and reply.

### Non-Functional
- **Highly Available:** The feed must always be accessible (AP system).
- **Low Latency:** Feed must load in < 200ms.
- **Eventual Consistency** is acceptable (if Alice tweets, Bob can wait 2 seconds to see it).
- **Scale:** 500M DAU, 1B tweets/day.

---

## 2. Capacity Estimation

| Metric | Value |
|---|---|
| Daily Active Users | 500M |
| Tweets per Day | 1B (avg 2 tweets/user) |
| Tweet Size (avg) | 300 bytes text + 200 bytes metadata = 500B |
| Storage/day | 1B * 500B = 500 GB/day text |
| Read QPS | 500M users * 10 feed loads/day = 5B reads/day ≈ 60K QPS |
| Write QPS | 1B tweets/day ≈ 12K QPS |
| Read:Write Ratio | ~5:1 (Read Heavy) |

---

## 3. API Design

```
POST   /v1/tweets          { user_id, text, media_ids[] }
GET    /v1/feed             { user_id, page_token, count }
POST   /v1/follow           { follower_id, followee_id }
DELETE /v1/follow           { follower_id, followee_id }
GET    /v1/tweets/{tweet_id}
POST   /v1/tweets/{tweet_id}/like
```

---

## 4. Database Schema

```sql
-- Users Table
CREATE TABLE Users (
    user_id BIGINT PRIMARY KEY,
    username VARCHAR(50),
    email VARCHAR(100),
    created_at TIMESTAMP
);

-- Tweets Table (Sharded by user_id)
CREATE TABLE Tweets (
    tweet_id BIGINT PRIMARY KEY,  -- Snowflake ID
    user_id BIGINT,
    content TEXT,
    media_url VARCHAR(500),
    created_at TIMESTAMP,
    INDEX idx_user_time (user_id, created_at DESC)
);

-- Follower Graph (Sharded by follower_id)
CREATE TABLE Followers (
    follower_id BIGINT,
    followee_id BIGINT,
    PRIMARY KEY (follower_id, followee_id)
);
```

---

## 5. High-Level Architecture

```
User App
   │
   ▼
[API Gateway + Load Balancer]
   │
   ├──► [Tweet Service] ──► [Tweets DB (Sharded MySQL/Cassandra)]
   │         │
   │         └──► [Fanout Service] ──► [Redis Feed Cache]
   │
   ├──► [Feed Service] ──► [Redis Feed Cache] (Read Path)
   │         │
   │         └──► Fallback: [Tweets DB] (Cache Miss)
   │
   ├──► [User Service] ──► [Users DB]
   │
   └──► [Follow Service] ──► [Graph DB / Followers Table]
```

---

## 6. The Core Problem: Feed Generation

This is the **#1 thing interviewers test you on**.

### Approach A: Fan-out on Write (Push Model)
1. Alice tweets.
2. The **Fanout Service** queries the Followers table: "Who follows Alice?" → [Bob, Charlie, Dave... 500 users].
3. The Fanout Service pushes Alice's `tweet_id` into each follower's pre-computed Redis Feed List.
4. When Bob opens the app, the Feed Service reads Bob's Redis list → gets tweet_ids → fetches tweet data → returns JSON.

**Pros:** Feed reads are blazing fast (O(1) from Redis).  
**Cons:** Celebrity Problem! If Elon Musk tweets, you must push the tweet_id into 150 MILLION Redis lists. This takes minutes and consumes massive compute.

### Approach B: Fan-out on Read (Pull Model)
1. Alice tweets. It's just stored in the Tweets DB.
2. When Bob opens the app, the Feed Service queries: "Get all followees of Bob → Get their latest tweets → Merge & Sort → Return".
3. This is computed on-the-fly for every request.

**Pros:** No Celebrity Problem. Writes are instant.  
**Cons:** Feed reads are slow (requires multiple DB lookups, merge-sort in memory).

### ✅ Approach C: Hybrid (What Twitter/Meta Actually Uses)
- **For regular users (< 10K followers):** Use **Fan-out on Write (Push)**. Pre-compute their followers' feeds.
- **For celebrities (> 10K followers):** Do **NOT** fan out. When Bob opens his feed, the Feed Service:
  1. Reads Bob's pre-computed Redis feed (from Push).
  2. Separately fetches the latest tweets from the celebrities Bob follows (from Pull).
  3. Merges them together in memory and returns.

---

## 7. Scaling & Key Decisions

| Component | Decision |
|---|---|
| Tweet Storage | Shard by `user_id` using Consistent Hashing |
| Feed Cache | Redis Cluster (each user's feed is a Sorted Set with tweet_ids scored by timestamp) |
| Media Storage | Amazon S3 + CloudFront CDN |
| Search | Elasticsearch for full-text tweet search |
| Trending Topics | Apache Kafka Streams processing real-time hashtag counts |
| Notifications | Kafka → Push Notification Service (FCM/APNS) |

---

## 8. Key Interview Talking Points
1. Always mention the **Celebrity/Hotspot Problem** and the Hybrid solution — this is what separates strong candidates.
2. Discuss **cache invalidation**: When Alice deletes a tweet, you need to pull that tweet_id out of millions of Redis feeds (or use lazy deletion at read time).
3. Mention **Ranking**: Real feeds aren't just chronological. ML models rank tweets by engagement probability (likes/retweets), recency, and relationship strength.
