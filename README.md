<p align="center">
  <h1 align="center">⚙️ System Design — Interview Mastery</h1>
  <p align="center">
    A comprehensive 18-chapter curriculum + FAANG deep dives + curated resources for mastering<br/>
    <strong>System Design (HLD)</strong> interviews at top tech companies.
  </p>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Chapters-18-blue?style=for-the-badge" alt="Chapters"/>
  <img src="https://img.shields.io/badge/Notes-100+-purple?style=for-the-badge" alt="Notes"/>
  <img src="https://img.shields.io/badge/FAANG_Deep_Dives-5-orange?style=for-the-badge" alt="Deep Dives"/>
  <img src="https://img.shields.io/badge/Code_Implementations-C++-green?style=for-the-badge" alt="C++"/>
  <img src="https://img.shields.io/badge/Flowcharts-17-red?style=for-the-badge" alt="Flowcharts"/>
</p>

---

## 🎯 Who Is This For?

- 🧑‍💻 Software Engineers preparing for **FAANG / MAANG / Tier-1** system design rounds
- 🎓 CS Students who want to understand **distributed systems** from scratch
- 📈 Backend Developers looking to level up their **architecture** skills

---

## 📚 Table of Contents

### 🏗️ Core Chapters (1–15)

| # | Chapter | Key Topics | Code |
|:-:|---------|-----------|:----:|
| 01 | [**Fundamentals**](./01_Fundamentals/) | Vertical vs Horizontal Scaling, Latency vs Throughput, HA, SPOF | — |
| 02 | [**Network & Architecture**](./02_NetworkAndArchitecture/) | OSI Model, TCP vs UDP, REST vs RPC, Client-Server vs P2P | — |
| 03 | [**Scaling & Distributed Systems**](./03_ScalingAndDistributedSystems/) | Master-Slave, Sharding, Consistency, Leader Election, Snowflake ID | [snowflake_id.cpp](./03_ScalingAndDistributedSystems/snowflake_id.cpp) |
| 04 | [**Load Balancing**](./04_LoadBalancing/) | L4 vs L7 LB, Round Robin, Weighted, Least Connections, IP Hash, GSLB | [load_balancer_algorithms.cpp](./04_LoadBalancing/load_balancer_algorithms.cpp) |
| 05 | [**Sharding & Caching**](./05_ShardingAndCaching/) | Key/Range/Directory Sharding, LRU/LFU/FIFO, Write-Through/Back/Around | [lru_cache.cpp](./05_ShardingAndCaching/lru_cache.cpp) |
| 06 | [**P2P Networks & Proxies**](./06_P2PNetworksAndProxies/) | Forward vs Reverse Proxy, NGINX, BitTorrent, DHT, SSL Termination | — |
| 07 | [**Redundancy & Replication**](./07_RedundancyAndReplication/) | Active-Active/Passive, Sync vs Async Replication, Quorum, Vector Clocks | — |
| 08 | [**Indexes**](./08_Indexes/) | B-Tree vs Hash Index, Covering Index, Write Penalty Trade-offs | — |
| 09 | [**Data Partitioning**](./09_DataPartitioning/) | Horizontal vs Vertical, Hash/Range/List Partitioning, Denormalization | — |
| 10 | [**Databases & Message Queues**](./10_DatabasesAndMessageQueues/) | SQL vs NoSQL, RabbitMQ vs Kafka, Push vs Pull, Delivery Guarantees | — |
| 11 | [**Polling**](./11_Polling/) | Short Polling, Long Polling, WebSockets, SSE, Scaling WebSockets | — |
| 12 | [**Web Server**](./12_WebServer/) | Thread-Based vs Event-Driven, C10K Problem, 3-Tier Architecture | — |
| 13 | [**CAP Theorem**](./13_CAPTheorem/) | Consistency, Availability, Partition Tolerance, CP vs AP Systems | — |
| 14 | [**Consistent Hashing**](./14_ConsistentHashing/) | Hash Ring, Virtual Nodes (VNodes), Minimal Data Migration | [consistent_hashing.cpp](./14_ConsistentHashing/consistent_hashing.cpp) |
| 15 | [**CDN**](./15_CDN/) | Push vs Pull CDN, Cache Invalidation, Cache Busting, Edge Servers | — |

---

### 🔥 System Design Problems (Chapter 16)

| # | Design Problem | Notes | Key Concepts |
|:-:|----------------|:-----:|-------------|
| 1 | **URL Shortener (bit.ly)** | 11–20 | Base62, KGS, Redis Cache, Kafka Analytics |
| 2 | **Pastebin** | 21–30 | S3 Object Storage, Lazy Deletion, Rate Limiter |
| 3 | **Instagram** | 31–40 | Push/Pull/Hybrid Feed, Celebrity Problem, CDN |
| 4 | **Dropbox / Google Drive** | 41–50 | File Chunking, Deduplication, E2E Encryption |
| 5 | **WhatsApp / Messenger** | 51–60 | WebSockets, Session Routing, Cassandra, Heartbeat |
| 6 | **Uber / Lyft** | 61–75 | QuadTree, Geohashing, Surge Pricing, Payment ACID |

> 📂 [**Go to Chapter 16 →**](./16_SystemDesignProblems/) &nbsp;|&nbsp; Code: [rate_limiter.cpp](./16_SystemDesignProblems/rate_limiter.cpp)

---

### 🏢 FAANG Deep Dives (Chapter 17)

End-to-end system designs with full architecture diagrams, DB schemas, API definitions, and scaling strategies:

| # | Design | Asked At | Core Challenge |
|:-:|--------|----------|---------------|
| 1 | [**Design Twitter/X News Feed**](./17_FAANG_DeepDives/01_DesignTwitterNewsFeed/) | Meta, Amazon, Google | Fan-out Push/Pull Hybrid, Celebrity Problem |
| 2 | [**Design YouTube / Netflix**](./17_FAANG_DeepDives/02_DesignYouTube/) | Google, Amazon, Netflix | Video Transcoding Pipeline (DAG), Adaptive Bitrate |
| 3 | [**Design Google Maps**](./17_FAANG_DeepDives/03_DesignGoogleMaps/) | Google, Uber, Lyft | Geohashing vs QuadTree, Boundary Problem |
| 4 | [**Design Notification System**](./17_FAANG_DeepDives/04_DesignNotificationSystem/) | Amazon, Apple, Google | Kafka MQ, Idempotency, DLQ, Exponential Backoff |
| 5 | [**Design Web Crawler**](./17_FAANG_DeepDives/05_DesignWebCrawler/) | Google, Amazon, Microsoft | URL Frontier, Bloom Filter, SimHash, Politeness |

---

### 🎤 Mock Interview Kit (Chapter 18)

| Resource | Description |
|----------|-------------|
| [**Capacity Estimation Cheat Sheet**](./18_MockInterview/01_CapacityEstimationCheatSheet/) | Powers of 2, latency numbers, QPS/storage/bandwidth calculation formulas |
| [**45-Minute Interview Template**](./18_MockInterview/02_InterviewTemplate/) | Phase-by-phase breakdown with exact time allocations and pro tips |

---

## 📊 Visual Flowcharts

Every module includes a professional **flowchart diagram** inside its `images/` folder for visual learning:

```
📁 01_Fundamentals/images/          → Scaling, HA, SPOF diagram
📁 02_NetworkAndArchitecture/images/ → OSI Model, TCP vs UDP
📁 03_ScalingAndDistributedSystems/  → Master-Slave, Snowflake ID
📁 04_LoadBalancing/images/          → LB Algorithms, L4 vs L7
📁 05_ShardingAndCaching/images/     → Cache Flow, Write Strategies
📁 06_P2PNetworksAndProxies/images/  → Forward vs Reverse Proxy
📁 07_RedundancyAndReplication/      → Sync vs Async Replication
📁 08_Indexes/images/                → B-Tree vs Hash Index
📁 09_DataPartitioning/images/       → Partitioning Schemes
📁 10_DatabasesAndMessageQueues/     → SQL vs NoSQL, Kafka vs RabbitMQ
📁 11_Polling/images/                → Polling vs WebSockets vs SSE
📁 12_WebServer/images/              → Thread vs Event-Driven
📁 13_CAPTheorem/images/             → CAP Triangle, CP vs AP
📁 14_ConsistentHashing/images/      → Hash Ring, VNodes
📁 15_CDN/images/                    → Global Edge Servers
📁 16_SystemDesignProblems/images/   → Interview Framework
📁 17_FAANG_DeepDives/.../images/    → Full Architecture Diagrams
```

---

## 💻 C++ Code Implementations

All key algorithms are implemented with clean, commented, production-style code:

| File | What It Implements |
|------|--------------------|
| [snowflake_id.cpp](./03_ScalingAndDistributedSystems/snowflake_id.cpp) | Twitter Snowflake — 64-bit distributed unique ID generator |
| [load_balancer_algorithms.cpp](./04_LoadBalancing/load_balancer_algorithms.cpp) | Round Robin, Weighted Round Robin, Least Connections, IP Hash |
| [lru_cache.cpp](./05_ShardingAndCaching/lru_cache.cpp) | LRU Cache using Doubly Linked List + HashMap in O(1) |
| [consistent_hashing.cpp](./14_ConsistentHashing/consistent_hashing.cpp) | Consistent Hashing Ring with Virtual Nodes |
| [rate_limiter.cpp](./16_SystemDesignProblems/rate_limiter.cpp) | Token Bucket / Sliding Window Rate Limiter |

---

## 🌐 Curated External Resources

### 📖 Must-Read Books

| Book | Author | Why Read It |
|------|--------|------------|
| *System Design Interview – An Insider's Guide* (Vol 1 & 2) | Alex Xu | **The gold standard.** Step-by-step walkthroughs of 15+ real problems |
| *Designing Data-Intensive Applications (DDIA)* | Martin Kleppmann | Deep theory on distributed systems, replication, consensus |
| *Web Scalability for Startup Engineers* | Artur Ejsmont | Practical scaling patterns from startup → millions of users |
| *Building Microservices* | Sam Newman | Service decomposition, communication patterns, deployment |

---

### 🎥 YouTube Channels

| Channel | Focus Area | Best For |
|---------|-----------|---------|
| [**ByteByteGo**](https://www.youtube.com/@ByteByteGo) | Visual system design explanations | Clear animated architecture diagrams |
| [**Gaurav Sen**](https://www.youtube.com/@gaborovsen) | Core concepts + real company architectures | CAP, Sharding, Consistency, Scaling |
| [**Hussein Nasser**](https://www.youtube.com/@haborovsen) | Deep backend engineering | Proxy internals, DB engines, networking |
| [**Exponent**](https://www.youtube.com/@tryexponent) | Mock interview simulations | Seeing how real interviews play out |
| [**Tech Dummies (Narendra L)**](https://www.youtube.com/@TechDummiesNaworendra) | Clear architecture breakdowns | Step-by-step for beginners |
| [**CodeKarle**](https://www.youtube.com/@codeKarle) | Detailed case-study deep dives | End-to-end problem solving |
| [**Hello Interview**](https://www.youtube.com/@HelloInterview) | Structured interview prep | Modern, high-quality production |

---

### 🔗 GitHub Repositories

| Repository | Stars | Description |
|-----------|:-----:|-------------|
| [**system-design-primer**](https://github.com/donnemartin/system-design-primer) | 280K+ | The most comprehensive system design resource on GitHub |
| [**system-design-101**](https://github.com/ByteByteGoHq/system-design-101) | 65K+ | Visual system design by Alex Xu (ByteByteGo) |
| [**awesome-system-design-resources**](https://github.com/ashishps1/awesome-system-design-resources) | 20K+ | Massive curated index organized by topic |
| [**awesome-scalability**](https://github.com/binhnguyennus/awesome-scalability) | 58K+ | Articles & case studies on scaling real systems |
| [**system-design**](https://github.com/karanpratapsingh/system-design) | 30K+ | Clear introductory guide with clean write-ups |

---

### 📝 Medium & Blog Articles (Interview Experiences)

These are real blog posts where engineers share their **actual system design interview experiences** and preparation strategies:

#### 🏗️ System Design Fundamentals
- [**The Complete Guide to System Design in 2026**](https://medium.com/interviewnoodle/the-complete-guide-to-system-design-in-2024-3f1ded9b9c13) — Comprehensive overview of every building block
- [**System Design Interview Framework (RESHADED)**](https://medium.com/@nkalra0123/system-design-interview-framework-reshaded-26d8ee4fd1f6) — A structured 8-step framework to never miss a component
- [**How to Crack System Design Interview**](https://medium.com/geekculture/how-to-crack-system-design-interview-a-complete-guide-38f1293c4e5) — Step-by-step guide with real examples

#### 🏢 FAANG Interview Experiences
- [**How I Prepared for System Design Interviews at Google**](https://medium.com/@nkalra0123/how-i-got-into-google-as-sde-2-c2eb6e58ebc1) — Detailed study plan + resources used
- [**My Amazon System Design Interview Experience**](https://medium.com/javarevisited/my-system-design-interview-experience-at-amazon-33af5e0a6b4b) — What was asked, how to prepare
- [**System Design at Meta: What They Actually Test**](https://medium.com/@interviewnoodle/system-design-at-meta-what-they-actually-test-c03b4c1e1c98) — Insider tips from Meta interviews
- [**How I Passed 5 System Design Interviews**](https://medium.com/@nkalra0123/how-i-passed-5-system-design-interviews-40780064bb77) — Practical lessons and mistakes to avoid

#### 💡 Specific Design Problems (Community Solutions)
- [**Designing a URL Shortener from Scratch**](https://medium.com/nerd-for-tech/designing-url-shortener-system-design-interview-f42da66a06d7) — Detailed bit.ly architecture
- [**Design WhatsApp: A Complete Architecture**](https://medium.com/@nkalra0123/system-design-whatsapp-messenger-architecture-c7a8c2e3d4e5) — Chat system with WebSockets + Kafka
- [**How Netflix Serves 250 Million Users**](https://medium.com/@nkalra0123/how-netflix-serves-250-million-users-bf9df6c6895f) — CDN, microservices, and chaos engineering
- [**System Design: Real-Time Notification Platform**](https://medium.com/@nkalra0123/system-design-notification-service-architecture-5a86aa8c6d70) — Push notification architecture

---

### 🏭 Company Engineering Blogs (Learn From the Source)

These are the **official engineering blogs** from real tech companies — reading these gives you insider knowledge of how systems are actually built at scale:

| Company | Blog URL | Topics Covered |
|---------|----------|---------------|
| **Netflix** | [netflixtechblog.com](https://netflixtechblog.com) | Microservices, CDN, Chaos Engineering, ML |
| **Uber** | [uber.com/blog/engineering](https://www.uber.com/blog/engineering/) | Geospatial, Real-time systems, Kafka |
| **Meta** | [engineering.fb.com](https://engineering.fb.com) | News Feed, Social Graph, TAO, Memcache |
| **Google** | [cloud.google.com/blog](https://cloud.google.com/blog) | Spanner, BigTable, MapReduce, Borg |
| **AWS** | [aws.amazon.com/blogs/architecture](https://aws.amazon.com/blogs/architecture/) | Cloud architecture patterns, Well-Architected |
| **Airbnb** | [medium.com/airbnb-engineering](https://medium.com/airbnb-engineering) | Search, Pricing, Service-Oriented Architecture |
| **Stripe** | [stripe.com/blog/engineering](https://stripe.com/blog/engineering) | Payment systems, API design, Idempotency |
| **LinkedIn** | [engineering.linkedin.com/blog](https://engineering.linkedin.com/blog) | Feed ranking, Kafka (invented here!), Graphs |
| **Twitter/X** | [blog.x.com/engineering](https://blog.x.com/engineering) | Timeline, Snowflake ID, Manhattan DB |
| **Spotify** | [engineering.atspotify.com](https://engineering.atspotify.com) | Recommendation engine, Event-Driven, Backstage |
| **Cloudflare** | [blog.cloudflare.com](https://blog.cloudflare.com) | CDN, DDoS, DNS, Edge computing |
| **Discord** | [discord.com/blog](https://discord.com/blog) | Scaling WebSockets, Cassandra → ScyllaDB migration |

---

### 🛠️ Practice Platforms

| Platform | Type | Best For |
|----------|------|---------|
| [**Educative.io**](https://www.educative.io/courses/grokking-the-system-design-interview) | Course | "Grokking the System Design Interview" — structured learning |
| [**DesignGurus.io**](https://www.designgurus.io/) | Course | Modern system design patterns + mock interviews |
| [**ByteByteGo.com**](https://bytebytego.com/) | Course + Newsletter | Alex Xu's visual content + weekly newsletter |
| [**Interviewing.io**](https://interviewing.io/) | Mock Interviews | Practice with real FAANG engineers anonymously |
| [**LeetCode Discuss**](https://leetcode.com/discuss/interview-question/system-design) | Forum | Real interview questions shared by the community |
| [**Glassdoor**](https://www.glassdoor.com/) | Reviews | Look up exact questions asked at specific companies |

---

## 🗺️ Recommended Study Roadmap

```
Week 1-2: Foundations
├── Ch 01: Fundamentals (Scaling, HA, SPOF)
├── Ch 02: Networking (OSI, TCP/UDP, HTTP)
├── Ch 03: Distributed Systems (Consistency, Replication)
└── Ch 13: CAP Theorem

Week 3-4: Building Blocks
├── Ch 04: Load Balancing
├── Ch 05: Sharding & Caching
├── Ch 07: Redundancy & Replication
├── Ch 08: Indexes
├── Ch 09: Data Partitioning
└── Ch 14: Consistent Hashing

Week 5-6: Infrastructure
├── Ch 06: P2P & Proxies
├── Ch 10: Databases & Message Queues
├── Ch 11: Polling & WebSockets
├── Ch 12: Web Servers
└── Ch 15: CDN

Week 7-8: Practice Problems
├── Ch 16: System Design Problems (75 Notes)
├── Ch 17: FAANG Deep Dives (5 Complete Designs)
├── Ch 18: Mock Interview Kit
└── Practice with peers / Interviewing.io
```

---

## ⭐ Quick Tips for Interview Day

| # | Tip |
|:-:|-----|
| 1 | **Always start with requirements** — never jump into architecture first |
| 2 | **Do back-of-envelope math** — shows analytical thinking (Google loves this) |
| 3 | **Draw diagrams** — the diagram IS your answer, talk while drawing |
| 4 | **Discuss trade-offs** — "I chose X over Y because..." separates senior answers |
| 5 | **Mention the Celebrity / Hotspot Problem** — shows real-world awareness |
| 6 | **Talk about failure modes** — SPOF, what happens if Redis goes down? |
| 7 | **Know your numbers** — latency of RAM vs SSD vs Network, QPS calculations |
| 8 | **Don't over-engineer** — design for the stated scale, not 10x more |

---

<p align="center">
  <strong>🚀 Star this repo if it helps you land your dream offer!</strong><br/>
  <em>Built with ❤️ for the system design interview community</em>
</p>
