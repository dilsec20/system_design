# Design YouTube / Netflix (Video Streaming Platform)

**Frequently Asked at:** Google, Amazon, Netflix, Meta, Microsoft

---

## 1. Requirements Clarification

### Functional
- Users can upload videos.
- Users can stream/watch videos with adaptive quality (240p to 4K).
- Users can search for videos.
- Users can comment, like, and subscribe to channels.
- Recommendation engine suggests videos.

### Non-Functional
- **High Availability** for streaming (AP system). Users should always be able to watch.
- **Low Latency** for playback buffering (< 200ms to start a video).
- **Durability:** An uploaded video must NEVER be lost.
- **Scale:** 2B MAU, 500 hours of video uploaded per minute.

---

## 2. Capacity Estimation

| Metric | Value |
|---|---|
| Monthly Active Users | 2B |
| Videos uploaded per minute | 500 hours |
| Average video size (after transcoding) | 500MB compressed |
| Storage per day | 500 hrs/min * 1440 min * 500MB ≈ **360 TB/day** |
| Read:Write Ratio | **200:1** (Massively Read Heavy) |

---

## 3. High-Level Architecture

```
User Upload                           User Playback
   │                                       │
   ▼                                       ▼
[API Gateway + LB]                  [API Gateway + LB]
   │                                       │
   ▼                                       ▼
[Upload Service]                    [Video Streaming Service]
   │                                       │
   ├──► [Object Store: S3]          ├──► [CDN Edge Servers (CloudFront/Akamai)]
   │       (Raw Video)              │       (Cached Transcoded Videos)
   │                                │
   ▼                                └──► Fallback: [Object Store: S3]
[Message Queue: Kafka]                      (Origin Server)
   │
   ▼
[Video Transcoding Workers]
   │
   ├──► Create 240p, 360p, 720p, 1080p, 4K versions
   ├──► Generate thumbnails
   └──► Store ALL versions back to S3
         │
         ▼
   [Metadata DB: MySQL/MongoDB]
   (video_id, title, user_id, s3_urls[], duration, upload_date)
```

---

## 4. The Core Problem: Video Transcoding Pipeline

This is **the make-or-break point** of the interview.

### Why Transcode?
A raw 4K video from a camera can be 50GB. Users on mobile with weak signal need a 240p version at 50MB. You must create multiple quality renditions.

### Architecture: Directed Acyclic Graph (DAG) Pipeline
YouTube's pipeline processes video in stages:
1. **Split:** The raw video is broken into small segments (e.g., 10-second chunks).
2. **Parallel Transcode:** Each chunk is independently transcoded into 6 different quality levels. This runs on hundreds of GPU servers in parallel (e.g., AWS Elastic Transcoder, or FFmpeg on Kubernetes).
3. **Packaging:** Chunks are packaged into streaming formats (HLS for Apple, DASH for others).
4. **Upload to CDN:** Each quality version is pushed to S3, and the CDN is pre-warmed.

### Adaptive Bitrate Streaming (ABR)
The video player on the client doesn't download one file. It downloads the video **chunk by chunk**. If the network is fast, it requests the 1080p chunk. If the network drops, it instantly switches to requesting 360p chunks. This is why your YouTube quality changes mid-video without buffering.

---

## 5. Database & Storage

| Data Type | Storage | Why? |
|---|---|---|
| Video Files (raw + transcoded) | Amazon S3 / Google Cloud Storage | Unlimited, durable object storage |
| Video Metadata (title, description, tags) | MySQL or MongoDB | Relational for structured queries |
| User Info | MySQL/PostgreSQL | ACID for accounts |
| View Count / Like Count | Redis | Incredibly fast atomic increment |
| Comments | Cassandra / DynamoDB | Write-heavy, scales horizontally |
| Search Index | Elasticsearch | Full-text search on titles/tags |
| Recommendations | ML Model (Spark/TensorFlow) | Collaborative filtering on watch history |

---

## 6. CDN Strategy (Critical!)

Serving 2B users streaming video from a single origin server is **impossible**. 99% of video traffic goes through a CDN.

**How it works:**
1. When a video goes viral, the CDN caches it on Edge Servers in 100+ cities globally.
2. A user in Tokyo hits the Tokyo Edge. Cache Hit = instant playback from local SSD, zero latency to origin.
3. A new, obscure video is a Cache Miss. The Edge Server pulls it from S3 Origin, caches it locally for next user.

**Cost Optimization:**
- Store only popular videos on all CDN edges (LRU eviction).
- For cold/unpopular videos, serve directly from S3 origin (cheaper than CDN).

---

## 7. Key Interview Talking Points

1. **Always mention the Transcoding Pipeline** — This is the biggest engineering challenge and the #1 differentiator in your answer.
2. **Mention ABR (Adaptive Bitrate)** — Shows you understand client-side engineering too.
3. **Discuss Cost** — Video storage is YouTube's biggest expense. Mention cold storage (S3 Glacier) for old, rarely watched videos.
4. **Copyright / Content Moderation** — Mention that during the transcoding pipeline, you can run a parallel ML stage to detect copyrighted audio (Content ID system) or harmful content.
