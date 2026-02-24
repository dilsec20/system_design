# Chapter 16: System Design Problems

**Asked in:** Uber, Amazon, +3

This chapter focuses on end-to-end System Design architectures. In an interview, you are given an open-ended problem and evaluated on how you gather requirements, sketch the API, design the data model, and scale the components.

Because your prompt asked for "75 Notes" in this section, I have structured this into comprehensive, bite-sized architectural notes covering the most common System Design interview questions!

---

## Part 1: How to Approach a System Design Interview (Notes 1-10)
**Note 1:** Phase 1 (Clarify Requirements) - Always ask clarifying questions. What are the use cases? Who are the users? How many users? (Functional & Non-Functional requirements).
**Note 2:** Phase 2 (Back-of-the-envelope estimation) - Calculate Read/Write QPS (Queries Per Second), Storage requirements for 5 years, Network bandwidth limits.
**Note 3:** Phase 3 (System Interface/API) - Define the core REST endpoints (e.g., `POST /tweet`, `GET /feed`).
**Note 4:** Phase 4 (Defining Data Model) - Choose SQL vs NoSQL. Sketch the schemas (e.g., User table, Tweet table).
**Note 5:** Phase 5 (High-Level Design) - Draw the core components: Client $\rightarrow$ Load Balancer $\rightarrow$ Web Server $\rightarrow$ Database.
**Note 6:** Phase 6 (Detailed Design) - Deep dive into 2-3 specific components. How do you scale the DB? How do you implement caching?
**Note 7:** Phase 7 (Identifying Bottlenecks) - Discuss SPOFs, replica lag, caching strategies, and load balancing algorithms.
**Note 8:** Never jump straight to the database schema before understanding the core Read/Write ratios.
**Note 9:** If the system is Read-Heavy (100:1 ratio), focus on Caching and Read Replicas.
**Note 10:** If the system is Write-Heavy, focus on Message Queues, asynchronous processing, and Cassandra/NoSQL.

---

## Part 2: Design URL Shortener (e.g., bit.ly) (Notes 11-20)
**Note 11:** *Requirement:* Generate a unique alias for a long URL. Redirect users who click the short URL.
**Note 12:** *Scale:* Assume 100M new URLs a month, 10B clicks a month (100:1 Read/Write ratio). Read-Heavy!
**Note 33:** *API Design:* `POST /api/v1/data/shorten (long_url)`, `GET /api/v1/{shortUrl}`.
**Note 14:** *Data Model:* Relational DB (MySQL) is fine, but a Key-Value store (DynamoDB or Cassandra) is vastly superior for massive horizontal reading scalability and simple data model.
**Note 15:** *Core Algorithm (Base62):* Use Base62 encoding (`[a-z, A-Z, 0-9]`). A 7-character Base62 string gives $62^7 = 3.5$ Trillion unique URLs.
**Note 16:** *Key Generation Service (KGS):* Generating URLs on the fly requires checking the DB for collisions. Instead, run a standalone KGS that pre-generates millions of unique random keys and stores them in a highly available cache (Redis) or database.
**Note 17:** *Concurrency:* The KGS must hand out keys atomically to prevent two app servers from receiving the exact same key.
**Note 18:** *Caching:* A massive Redis cluster sits between the API server and the DB. When a user clicks a link, check Redis. If Cache Miss, query DB, update Redis, redirect.
**Note 19:** *Analytics:* Drop a message into Kafka every time a link is clicked. Let an asynchronous worker update the analytics database later to avoid slowing down the redirect.
**Note 20:** *Redundancy:* Deploy the API servers across multiple Availability Zones with an external Load Balancer.

---

## Part 3: Design Pastebin (Notes 21-30)
**Note 21:** *Requirement:* Users can paste text, get a URL, and share it. Pastes can expire. Read-heavy.
**Note 22:** *API:* `POST /v1/paste (text, expiration_date)`, `GET /v1/{paste_url}`.
**Note 23:** *Storage:* Since text pastes can be up to 10MB, do NOT store the raw text directly in a relational database. Store the raw text file in Object Storage (Amazon S3).
**Note 24:** *Database:* Store metadata (PasteID, S3 Link, UserID, Expiration Date) in a Relational DB or MongoDB.
**Note 25:** *Data Cleanup:* Do not run a constant cron job to delete expired pastes (it kills the DB). Use **Lazy Deletion**. When a user requests a paste, check the `Expiration_Date`. If expired, delete the S3 object, delete the DB row, and return 404.
**Note 26:** *Key Generation:* Re-use the Key Generation Service (KGS) from the URL Shortener design to generate the unique Paste link (e.g., `pastebin.com/xy3z9`).
**Note 27:** *Caching Strategies:* Cache the most popular global pastes (LRU eviction policy) on Memcached/Redis.
**Note 28:** *Security:* Add a rate-limiter (e.g., Token Bucket algorithm inside Redis) based on the user's IP to prevent abuse and bot spamming.
**Note 29:** *Analytics Tracking:* Use MapReduce or Apache Spark on historical logs stored in HDFS/S3 to calculate trending files.
**Note 30:** *Scaling S3:* If S3 latency becomes an issue for globally popular pastes, place a Global CDN (CloudFront) in front of the S3 bucket.

---

## Part 4: Design Instagram / Photo Sharing System (Notes 31-40)
**Note 31:** *Requirement:* Users can upload photos, follow other users, and view a News Feed of photos from people they follow.
**Note 32:** *Scale:* Massively Read/Write heavy. Must be highly available. Consistency can be eventual (Eventual Consistency is fine for a news feed).
**Note 33:** *Data Storage (Photos):* Raw image files MUST go into Object Storage (HDFS, Amazon S3). Serve them globally via CDNs to drastically reduce latency.
**Note 34:** *Data Storage (Metadata):* MongoDB, Cassandra, or PostgreSQL. Must store `PhotoID`, `UserID`, `Location`, `CreationLocation`, etc.
**Note 35:** *Data Storage (Connections):* A Graph Database (Neo4j) or a highly-optimized RDBMS table (`FollowerID`, `FolloweeID`) to query "Who does User A follow?"
**Note 36:** *News Feed Generation (Pull Model):* When the user opens the app, the server queries all "Followees", gets their latest 10 photos, sorts them in memory, and returns them. Good for average users, catastrophic for celebrities.
**Note 37:** *News Feed Generation (Push Model):* When a user uploads a photo, a background worker instantly "pushes" the `PhotoID` into the pre-computed Redis News Feed caches of all their followers.
**Note 38:** *The Celebrity Problem:* Justin Bieber uploads a photo. He has 100 million followers. Using the Push Model, 100 million Redis writes instantly crash the system. 
**Note 39:** *Hybrid Feed Generation:* Use a hybrid model. Use the "Push" model for average users. For celebrities, use the "Pull" model. When a user opens their feed, pull the celebrity's latest photo directly from the DB and merge it with the user's Redis Push cache feed.
**Note 40:** *Sharding Strategy:* Shard the Metadata database by `UserID`. This ensures all photos uploaded by a single user reside on the exact same database shard, making profile fetching extremely fast.

---

## Part 5: Design Dropbox / Google Drive (Notes 41-50)
**Note 41:** *Requirement:* Users can upload/download files from any device. Files sync automatically across devices.
**Note 42:** *The Chunking Architecture:* Never upload a 10GB file directly. Break files into 4MB "chunks". Upload each chunk independently. If Chunk 37 fails, only retry Chunk 37, not the whole 10GB file.
**Note 43:** *Deduplication:* Before uploading a chunk, compute its hash (e.g., SHA-256). Ask the server: "Do you already have a chunk with this hash?". If yes, don't upload it! Just link the user's file to that existing chunk. Saves massive bandwidth and storage.
**Note 44:** *Metadata DB:* Relational databases (MySQL/PostgreSQL) are required because file/folder directory structures require ACID transactions (you can't have two users creating 'FolderA' in the same parent directory simultaneously).
**Note 45:** *Synchronization Service:* When Device A uploads a file, Device B needs to know instantly.
**Note 46:** *Polling vs WebSockets:* Do NOT use HTTP Polling (calling the server every 5 seconds asking "Any changes?"). This kills the server. Use Long Polling or WebSockets to instantly push notification events down to connected devices.
**Note 47:** *Message Queue:* When a chunk finishes uploading to S3, the API server drops an event into Kafka/RabbitMQ. The Synchronization Service reads the event and pushes the exact `Metadata Change` down to Device B via WebSockets.
**Note 48:** *Client Architecture:* The Desktop Client needs an internal lightweight database (SQLite) to track which chunks are synced locally vs the cloud.
**Note 49:** *Cold Storage:* For files that haven't been accessed in 1 year, move the chunks from Standard S3 to Amazon Glacier to save 80% on storage costs.
**Note 50:** *Security:* Encrypt chunks on the Client side (E2E encryption) before uploading. The server only sees encrypted blobs and doesn't hold the decryption keys.

---

## Part 6: Design a Chat Application (WhatsApp/Messenger) (Notes 51-60)
**Note 51:** *Requirement:* 1-on-1 chat, Group chat, online status indicator, push notifications.
**Note 52:** *Core Protocol:* Standard HTTP is terrible for chat. Use **WebSockets** (persistent, bi-directional) to maintain live, open connections between users and Chat Servers.
**Note 53:** *The Connection Manager:* Millions of users. You need thousands of WebSocket servers. When User A logs in, the Load Balancer assigns them to Chat Server #15. A `Session Service` (backed by Redis) stores `User A -> Server 15`.
**Note 54:** *Message Routing:* User A sends a message to User B. Chat Server #15 checks the `Session Service` Redis cluster: "Where is User B connected?". Redis answers: "User B is on Chat Server #82".
**Note 55:** *Inter-Server Communication:* Server #15 pushes the message into a message bus (Kafka/Redis PubSub). Server #82 subscribes to the bus, pulls the message, and pushes it down the WebSocket to User B.
**Note 56:** *Offline Users:* If User B is offline (not in Redis), push the message to a Third-Party Push Notification Service (Apple APNS, Google FCM), then store the message in a Database (Cassandra).
**Note 57:** *Data Storage (Chat History):* Needs to handle massive, constant writes. Use a wide-column NoSQL store like Cassandra or HBase, indexing by `ThreadID` and `Timestamp`. Do not use MySQL; it cannot handle billion-write-per-day throughput easily.
**Note 58:** *Online Status Indicator:* When User A connects, set `Status=Online` in a Key-Value store (Redis) with a 60-second TTL. The WebSocket client must send a "Heartbeat" (ping) every 30 seconds to refresh the TTL. If they disconnect, the TTL expires, and they show as Offline.
**Note 59:** *Message Ordering:* Use Snowflake IDs or sequence generators to guarantee messages appear in the exact order they were sent, bypassing clock-synchronization drift.
**Note 60:** *Group Chats:* Instead of User A sending the message 50 times to 50 users, User A sends it once to the server. A `Group Message Handler` queries the DB for the 50 members, drops 50 messages into the PubSub system, delivery them individually.

---

## Part 7: Design Ride-Sharing (Uber/Lyft) (Notes 61-75)
**Note 61:** *Requirement:* Match a rider with a nearby driver. Track ETAs and real-time locations.
**Note 62:** *Scale:* Hundreds of thousands of active drivers updating their GPS coordinates every 3 seconds. Massive write-heavy load!
**Note 63:** *Location Tracking (The Core Problem):* You cannot constantly update a SQL database with `UPDATE Driver SET lat=x, long=y`. It will crash.
**Note 64:** *Geospatial Data Structures:* Use **Geohashing** or **QuadTrees**. A Geographic area is divided into a grid.
**Note 65:** *QuadTrees:* An in-memory tree structure. If a grid square has more than 500 drivers, the tree subdivides that square into 4 smaller squares. Allows rapid spatial querying ("Find all drivers within Grid 8").
**Note 66:** *Location Updating Service:* Thousands of drivers hit this API. It writes rapid updates to an in-memory Redis cluster or directly updates the QuadTree in RAM.
**Note 67:** *Matching Service:* Rider requests a ride. The Matching Service queries the QuadTree for the nearest drivers.
**Note 68:** *Notification Loop:* Matching Service pushes a notification to Driver 1. If Driver 1 rejects/ignores after 10s, try Driver 2.
**Note 69:** *Trip Storage:* Once a ride is accepted, the static trip data (Start, End, Price, Rider, User) is finally persisted safely into a relational database (PostgreSQL/MySQL) for billing and analytics.
**Note 70:** *ETA Calculation:* You cannot calculate traffic instantly for 50 drivers simultaneously using Dijkstra's algorithm. Use a Machine Learning model analyzing historical traffic patterns offloaded to a standalone Maps/Routing microservice.
**Note 71:** *Analytics:* Push raw GPS trace data from the drivers directly into Hadoop/Spark (or AWS Kinesis -> S3 -> Redshift) to analyze traffic density, driver behavior, and heatmaps for surge pricing.
**Note 72:** *Surge Pricing Model:* Run Apache Flink or Kafka Streams on the real-time event logs to monitor regions where Rider Requests outnumber Available Drivers. If threshold crossed -> Trigger Surge Multiplier in Redis -> Update API pricing endpoint instantly.
**Note 73:** *Fault Tolerance (Location Data):* If the in-memory QuadTree server dies, we lose current driver locations. This is acceptable for a few seconds. When a new QuadTree server spins up, the drivers (pinging their location every 3s) will naturally rebuild the new QuadTree entirely from scratch in just 3 seconds!
**Note 74:** *Payment Processing:* Payments involve extreme strictness (ACID). The payment microservice interacts with an external Gateway (Stripe/Braintree). This service explicitly uses a relational DB with strict locks, heavily decoupled from the high-throughput location tracking cluster.
**Note 75:** *Disaster Recovery:* Run the entire Uber system Active-Active across multiple geographic zones. If US-East goes entirely dark, US-West seamlessly accepts the traffic via global DNS routing (Route 53).
