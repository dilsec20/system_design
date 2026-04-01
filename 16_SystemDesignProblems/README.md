# Chapter 16: System Design Problems

**Asked in:** Uber, Amazon, +3

## 📊 Visual Flowchart

![System Design Interview Framework Flowchart](./images/system_design_problems_flowchart.png)

This chapter focuses on end-to-end System Design architectures. In an interview, you are given an open-ended problem and evaluated on how you gather requirements, sketch the API, design the data model, and scale the components.

> 💡 **75 Notes** structured into comprehensive, bite-sized architectural notes covering the most common System Design interview questions!

---

## Part 1: How to Approach a System Design Interview (Notes 1-10)

### Note 1: Phase 1 — Clarify Requirements
Always ask clarifying questions first. What are the use cases? Who are the users? How many users?
- Define **Functional Requirements** (what the system does)
- Define **Non-Functional Requirements** (performance, availability, scalability)

### Note 2: Phase 2 — Back-of-the-Envelope Estimation
Calculate and present rough numbers:
- **Read/Write QPS** (Queries Per Second)
- **Storage requirements** for 5 years
- **Network bandwidth** limits

### Note 3: Phase 3 — System Interface / API Design
Define the core REST endpoints. Example:
```
POST /tweet        → Create a tweet
GET  /feed         → Get user's news feed
GET  /user/:id     → Get user profile
```

### Note 4: Phase 4 — Defining Data Model
- Choose **SQL vs NoSQL**
- Sketch the schemas (e.g., `Users` table, `Tweets` table)
- Identify relationships and access patterns

### Note 5: Phase 5 — High-Level Design (HLD)
Draw the core components:
```
Client → Load Balancer → Web Server → Cache → Database
```
Keep it simple first, then expand.

### Note 6: Phase 6 — Detailed Design (Deep Dive)
Deep dive into **2-3 specific components**:
- How do you scale the DB? (Sharding, Replication)
- How do you implement caching? (Redis, Write-Through vs Write-Back)
- How do you handle failures? (Retry, DLQ)

### Note 7: Phase 7 — Identifying Bottlenecks
Discuss potential issues:
- **SPOFs** (Single Points of Failure)
- **Replica lag**
- **Caching strategies** (invalidation, stampede)
- **Load balancing algorithms**

### Note 8: Schema Timing
> ⚠️ Never jump straight to the database schema before understanding the core **Read/Write ratios**. The ratio dictates the entire architecture.

### Note 9: Read-Heavy Systems (100:1 Ratio)
If the system is **Read-Heavy**, focus on:
- ✅ Caching (Redis/Memcached)
- ✅ Read Replicas
- ✅ CDNs for static content

### Note 10: Write-Heavy Systems
If the system is **Write-Heavy**, focus on:
- ✅ Message Queues (Kafka/RabbitMQ)
- ✅ Asynchronous processing
- ✅ Cassandra / NoSQL for horizontal write scaling

---

## Part 2: Design URL Shortener — bit.ly (Notes 11-20)

### Note 11: Requirement
Generate a unique short alias for a long URL. Redirect users who click the short URL to the original destination.

### Note 12: Scale Estimation
- **100M** new URLs per month
- **10B** clicks per month
- **100:1 Read/Write ratio** → Read-Heavy!

### Note 13: API Design
```
POST /api/v1/data/shorten   → Body: { long_url }  → Returns: short_url
GET  /api/v1/{shortUrl}     → 301 Redirect to original long URL
```

### Note 14: Data Model
- Relational DB (MySQL) is fine for small scale
- A **Key-Value store** (DynamoDB or Cassandra) is vastly superior for massive horizontal read scalability and the simple data model (key → URL)

### Note 15: Core Algorithm — Base62 Encoding
Use Base62 encoding (`[a-z, A-Z, 0-9]`):
- A 7-character Base62 string gives **62⁷ = 3.5 Trillion** unique URLs
- More than enough for decades of operation

### Note 16: Key Generation Service (KGS)
Generating URLs on the fly requires checking the DB for collisions (slow!). Instead:
- Run a standalone **KGS** that pre-generates millions of unique random keys
- Store them in a highly available cache (Redis) or database
- App servers simply **fetch** a key from KGS when needed

### Note 17: Concurrency
The KGS must hand out keys **atomically** to prevent two app servers from receiving the exact same key. Use distributed locks or atomic DB operations.

### Note 18: Caching Layer
A massive **Redis cluster** sits between the API server and the DB:
1. User clicks short link
2. Check Redis → **Cache Hit** → Redirect instantly
3. **Cache Miss** → Query DB → Update Redis → Redirect

### Note 19: Analytics
- Drop a message into **Kafka** every time a link is clicked
- Let an asynchronous worker update the analytics database later
- This avoids slowing down the redirect response

### Note 20: Redundancy
Deploy the API servers across **multiple Availability Zones** with an external Load Balancer for fault tolerance.

---

## Part 3: Design Pastebin (Notes 21-30)

### Note 21: Requirement
Users can paste text, get a unique URL, and share it. Pastes can have an expiration date. System is **Read-Heavy**.

### Note 22: API Design
```
POST /v1/paste    → Body: { text, expiration_date }  → Returns: paste_url
GET  /v1/{paste_url}  → Returns: paste content
```

### Note 23: Storage Architecture
Since text pastes can be up to **10MB**, do NOT store the raw text directly in a relational database.
- Store the raw text file in **Object Storage (Amazon S3)**
- This keeps the DB lean and fast

### Note 24: Database (Metadata)
Store metadata in a Relational DB or MongoDB:
- `PasteID`, `S3 Link`, `UserID`, `Expiration Date`, `Created At`

### Note 25: Data Cleanup — Lazy Deletion
> ⚠️ Do NOT run a constant cron job to delete expired pastes — it kills the DB.

Use **Lazy Deletion**:
1. When a user requests a paste, check the `Expiration_Date`
2. If expired → delete the S3 object → delete the DB row → return `404`

### Note 26: Key Generation
Re-use the **Key Generation Service (KGS)** from the URL Shortener design to generate the unique Paste link (e.g., `pastebin.com/xy3z9`).

### Note 27: Caching Strategies
Cache the most popular global pastes using:
- **LRU eviction policy** on Memcached/Redis
- This serves hot pastes from RAM instead of S3

### Note 28: Security — Rate Limiting
Add a rate-limiter (e.g., **Token Bucket algorithm** inside Redis) based on the user's IP to prevent abuse and bot spamming.

### Note 29: Analytics Tracking
Use **MapReduce** or **Apache Spark** on historical logs stored in HDFS/S3 to calculate trending files.

### Note 30: Scaling S3
If S3 latency becomes an issue for globally popular pastes, place a **Global CDN (CloudFront)** in front of the S3 bucket.

---

## Part 4: Design Instagram / Photo Sharing System (Notes 31-40)

### Note 31: Requirement
Users can upload photos, follow other users, and view a **News Feed** of photos from people they follow.

### Note 32: Scale
- Massively **Read/Write heavy**
- Must be **Highly Available**
- **Eventual Consistency** is acceptable for a news feed

### Note 33: Data Storage — Photos
Raw image files **MUST** go into Object Storage (HDFS, Amazon S3). Serve them globally via **CDNs** to drastically reduce latency.

### Note 34: Data Storage — Metadata
Use MongoDB, Cassandra, or PostgreSQL. Must store:
- `PhotoID`, `UserID`, `Location`, `CreationTimestamp`, `Tags`, etc.

### Note 35: Data Storage — Connections (Follow Graph)
- A **Graph Database** (Neo4j) for complex relationship queries
- OR a highly-optimized RDBMS table: `(FollowerID, FolloweeID)`
- Query: "Who does User A follow?"

### Note 36: News Feed Generation — Pull Model
When the user opens the app:
1. Server queries all "Followees"
2. Gets their latest 10 photos
3. Sorts them in memory
4. Returns the feed

✅ Good for average users | ❌ Catastrophic for celebrities

### Note 37: News Feed Generation — Push Model (Fan-out on Write)
When a user uploads a photo:
1. A background worker instantly **pushes** the `PhotoID`
2. Into the pre-computed **Redis News Feed caches** of all their followers

✅ Fast reads | ❌ Celebrity Problem

### Note 38: The Celebrity Problem 🚨
Justin Bieber uploads a photo. He has **100 million followers**. Using the Push Model → **100 million Redis writes** instantly crash the system.

### Note 39: Hybrid Feed Generation ✅
The **real-world solution** (used by Instagram/Twitter):
- **Push model** for average users (< 10K followers)
- **Pull model** for celebrities (> 10K followers)
- When a user opens their feed → merge the Redis Push cache + freshly pulled celebrity posts

### Note 40: Sharding Strategy
Shard the Metadata database by `UserID`. This ensures all photos uploaded by a single user reside on the **exact same database shard**, making profile fetching extremely fast.

---

## Part 5: Design Dropbox / Google Drive (Notes 41-50)

### Note 41: Requirement
Users can upload/download files from any device. Files **sync automatically** across all devices.

### Note 42: The Chunking Architecture
> Never upload a 10GB file directly!

- Break files into **4MB "chunks"**
- Upload each chunk independently
- If Chunk 37 fails → only retry Chunk 37, not the whole 10GB file

### Note 43: Deduplication
Before uploading a chunk:
1. Compute its hash (e.g., **SHA-256**)
2. Ask the server: "Do you already have a chunk with this hash?"
3. If **yes** → Don't upload it! Just link the user's file to that existing chunk
4. Saves massive bandwidth and storage

### Note 44: Metadata DB
**Relational databases** (MySQL/PostgreSQL) are required because:
- File/folder directory structures require **ACID transactions**
- You can't have two users creating `FolderA` in the same parent directory simultaneously

### Note 45: Synchronization Service
When Device A uploads a file, **Device B needs to know instantly**. This requires a real-time notification system.

### Note 46: Polling vs WebSockets
> ⚠️ Do NOT use HTTP Polling (calling the server every 5 seconds asking "Any changes?"). This kills the server.

Use **Long Polling** or **WebSockets** to instantly push notification events down to connected devices.

### Note 47: Message Queue Integration
1. Chunk finishes uploading to S3
2. API server drops an event into **Kafka/RabbitMQ**
3. The Synchronization Service reads the event
4. Pushes the exact `Metadata Change` down to Device B via WebSockets

### Note 48: Client Architecture
The Desktop Client needs an internal lightweight database (**SQLite**) to track:
- Which chunks are synced locally vs the cloud
- Conflict resolution metadata

### Note 49: Cold Storage
For files that haven't been accessed in **1 year**:
- Move chunks from Standard S3 → **Amazon Glacier**
- Saves **80% on storage costs**

### Note 50: Security — End-to-End Encryption
Encrypt chunks **on the Client side** (E2E encryption) before uploading. The server only sees encrypted blobs and **doesn't hold the decryption keys**.

---

## Part 6: Design a Chat Application — WhatsApp/Messenger (Notes 51-60)

### Note 51: Requirement
- 1-on-1 chat
- Group chat
- Online status indicator
- Push notifications

### Note 52: Core Protocol — WebSockets
Standard HTTP is terrible for chat. Use **WebSockets** (persistent, bi-directional) to maintain live, open connections between users and Chat Servers.

### Note 53: The Connection Manager
With millions of users, you need thousands of WebSocket servers:
1. User A logs in
2. The Load Balancer assigns them to **Chat Server #15**
3. A `Session Service` (backed by Redis) stores: `User A → Server 15`

### Note 54: Message Routing
1. User A sends a message to User B
2. Chat Server #15 checks the `Session Service` Redis cluster
3. Redis answers: "User B is on **Chat Server #82**"

### Note 55: Inter-Server Communication
1. Server #15 pushes the message into a **message bus** (Kafka/Redis PubSub)
2. Server #82 subscribes to the bus, pulls the message
3. Pushes it down the open WebSocket to User B

### Note 56: Handling Offline Users
If User B is offline (not in Redis):
1. Push the message to a **Third-Party Push Notification Service** (Apple APNS, Google FCM)
2. Store the message in a **Database (Cassandra)** for later retrieval

### Note 57: Data Storage — Chat History
Needs to handle **massive, constant writes**:
- ✅ Use a wide-column NoSQL store like **Cassandra** or **HBase**
- ✅ Index by `ThreadID` and `Timestamp`
- ❌ Do NOT use MySQL — it cannot handle billion-write-per-day throughput easily

### Note 58: Online Status Indicator
1. When User A connects → set `Status=Online` in Redis with **60-second TTL**
2. WebSocket client sends a **Heartbeat (ping)** every 30 seconds to refresh the TTL
3. If they disconnect → the TTL expires → they show as **Offline**

### Note 59: Message Ordering
Use **Snowflake IDs** or sequence generators to guarantee messages appear in the exact order they were sent, bypassing clock-synchronization drift across distributed servers.

### Note 60: Group Chats
1. User A sends a message once to the server
2. A `Group Message Handler` queries the DB for the 50 members
3. Drops **50 individual messages** into the PubSub system
4. Delivers them individually to each member's Chat Server

---

## Part 7: Design Ride-Sharing — Uber/Lyft (Notes 61-75)

### Note 61: Requirement
Match a rider with a nearby driver. Track ETAs and real-time locations on a map.

### Note 62: Scale
- Hundreds of thousands of active drivers updating their **GPS coordinates every 3 seconds**
- Massive **write-heavy** load!

### Note 63: Location Tracking — The Core Problem
> ⚠️ You CANNOT constantly update a SQL database with `UPDATE Driver SET lat=x, long=y`. It will crash under this write volume.

### Note 64: Geospatial Data Structures
Use **Geohashing** or **QuadTrees** to divide a geographic area into a searchable grid.

### Note 65: QuadTrees
An **in-memory tree structure**:
- If a grid square has more than 500 drivers → the tree **subdivides** that square into 4 smaller squares
- Allows rapid spatial querying: "Find all drivers within Grid 8"
- Dense areas (like Manhattan) are deeply subdivided; sparse areas remain as one large cell

### Note 66: Location Updating Service
Thousands of drivers hit this API. It writes rapid updates to:
- An **in-memory Redis cluster**, OR
- Directly updates the **QuadTree in RAM**

### Note 67: Matching Service
1. Rider requests a ride
2. The Matching Service queries the QuadTree for the **nearest drivers**
3. Ranks them by distance, ETA, and driver rating

### Note 68: Notification Loop
1. Matching Service pushes a notification to **Driver 1**
2. If Driver 1 rejects/ignores after **10 seconds** → try **Driver 2**
3. Repeat until a driver accepts

### Note 69: Trip Storage
Once a ride is accepted, the static trip data is persisted to a **relational database** (PostgreSQL/MySQL):
- Start location, End location, Price, Rider, Driver, Timestamps
- Used for billing and analytics

### Note 70: ETA Calculation
> You cannot calculate traffic instantly for 50 drivers simultaneously using Dijkstra's algorithm.

Use a **Machine Learning model** analyzing historical traffic patterns, offloaded to a standalone **Maps/Routing microservice**.

### Note 71: Analytics Pipeline
Push raw GPS trace data from drivers into **Hadoop/Spark** (or AWS Kinesis → S3 → Redshift) to analyze:
- Traffic density heatmaps
- Driver behavior patterns
- Surge pricing zones

### Note 72: Surge Pricing Model
1. Run **Apache Flink** or **Kafka Streams** on real-time event logs
2. Monitor regions where `Rider Requests > Available Drivers`
3. If threshold crossed → Trigger **Surge Multiplier** in Redis
4. Update API pricing endpoint instantly

### Note 73: Fault Tolerance — Location Data
If the in-memory QuadTree server dies → we lose current driver locations. **This is acceptable** for a few seconds!
- When a new QuadTree server spins up, the drivers (pinging their location every 3s) will naturally **rebuild the entire QuadTree from scratch in just 3 seconds**

### Note 74: Payment Processing
Payments require extreme strictness (**ACID**):
- The payment microservice interacts with an external Gateway (**Stripe/Braintree**)
- Uses a **relational DB with strict locks**
- Heavily decoupled from the high-throughput location tracking cluster

### Note 75: Disaster Recovery
Run the entire Uber system **Active-Active** across multiple geographic zones:
- If US-East goes entirely dark → US-West seamlessly accepts the traffic
- Via **global DNS routing (Route 53)**
