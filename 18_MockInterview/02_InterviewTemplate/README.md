# The 45-Minute System Design Interview Template

**Use this exact structure to ace any System Design round at FAANG.**

---

## ⏱️ Time Breakdown

| Phase | Time | What to Do |
|---|---|---|
| **Phase 1: Requirements** | 5 min | Clarify scope, ask questions |
| **Phase 2: Estimation** | 3 min | Back-of-envelope math |
| **Phase 3: API Design** | 3 min | Define REST endpoints |
| **Phase 4: Data Model** | 5 min | SQL vs NoSQL, schema design |
| **Phase 5: High-Level Design** | 10 min | Draw the architecture diagram |
| **Phase 6: Deep Dive** | 15 min | Scale 2-3 critical components |
| **Phase 7: Wrap-Up** | 4 min | Discuss bottlenecks, monitoring |

---

## Phase 1: Requirements Clarification (5 min)

**NEVER start designing without asking these questions:**

### Functional Requirements (What does the system DO?)
- "What are the core features we need to support?"
- "Should we support feature X?" (shows you think about scope)
- Example for URL Shortener: "Should we support custom aliases? Analytics? Expiration?"

### Non-Functional Requirements (Quality Attributes)
- "How many users? DAU/MAU?"
- "What's the read-to-write ratio?"
- "Do we need strong consistency, or is eventual consistency OK?"
- "What's the acceptable latency? (< 200ms? < 500ms?)"
- "Do we need high availability? (99.99%?)"

### 🎯 Pro Tip: Write these requirements on the whiteboard!
```
Functional:                    Non-Functional:
[x] Shorten URLs               - 100M DAU
[x] Redirect short → long      - Read:Write = 100:1
[x] Custom aliases (optional)   - Latency < 200ms
[x] Analytics (click count)     - High Availability (AP)
```

---

## Phase 2: Back-of-Envelope Estimation (3 min)

Calculate these QUICKLY. Round aggressively.

```
QPS:
  Write QPS = 100M * 1 URL/day / 100K sec = ~1,000 QPS
  Read QPS  = 100M * 10 redirects/day / 100K sec = ~10,000 QPS

Storage (5 years):
  1000 writes/sec * 86,400 sec * 365 days * 5 years * 500 bytes
  ≈ 80 TB

Bandwidth:
  Read: 10,000 QPS * 500 bytes = 5 MB/s (very manageable!)
```

---

## Phase 3: API Design (3 min)

Just list the core REST endpoints. Keep it simple.

```
POST   /api/v1/urls          { long_url, custom_alias?, expiry? }
  → Returns: { short_url }

GET    /api/v1/{short_url}
  → Returns: 301 Redirect to long_url

GET    /api/v1/analytics/{short_url}
  → Returns: { click_count, created_at }
```

---

## Phase 4: Data Model (5 min)

### Choose SQL vs NoSQL
| Factor | SQL ✅ | NoSQL ✅ |
|---|---|---|
| Need complex JOINs? | Yes | No |
| Need strict ACID? | Yes | No |
| Simple Key-Value lookups? | No | Yes |
| Need massive horizontal scale? | No | Yes |

### Design the Schema
```sql
-- URL Shortener → Key-Value model → DynamoDB / Cassandra is ideal.
-- But MySQL works fine too at this scale.

TABLE url_mappings (
    short_url VARCHAR(7) PRIMARY KEY,  -- The hash/alias
    long_url  TEXT NOT NULL,
    user_id   BIGINT,
    created_at TIMESTAMP,
    expires_at TIMESTAMP,
    click_count INT DEFAULT 0
);
```

---

## Phase 5: High-Level Design (10 min) ⭐ MOST IMPORTANT ⭐

Draw this diagram on the whiteboard:

```
Client
  │
  ▼
[Load Balancer (NGINX)]
  │
  ├──► [API Servers (Stateless, Auto-Scaled)]
  │         │
  │         ├──► [Cache Cluster (Redis)]
  │         │       Cache Hit → return long_url instantly
  │         │
  │         └──► [Database (MySQL / Cassandra)]
  │                 Cache Miss → query DB → populate cache → return
  │
  ├──► [Key Generation Service (KGS)]
  │         Pre-generates unique short keys
  │         Stores unused keys in Redis/DB
  │
  └──► [Analytics Service]
            Async worker reads from Kafka and updates click counts
```

---

## Phase 6: Deep Dive (15 min) ⭐ THIS IS WHERE YOU WIN OR LOSE ⭐

Pick 2-3 components and go deep. The interviewer will guide you, but here are the common deep-dives:

### Deep Dive 1: How do you generate unique short URLs?
- **Option A: Hash the URL (MD5/SHA-256)** → Take first 7 chars. Collision risk!
- **Option B: Base62 Auto-increment Counter** → Simple, but counter is a SPOF.
- **Option C (Best): Key Generation Service (KGS)** → Pre-generates millions of keys offline. App servers grab keys from KGS atomically. Zero collision.

### Deep Dive 2: How do you handle high read traffic?
- **Cache (Redis):** Store `short_url → long_url` mapping. 90%+ cache hit rate.
- **Read Replicas:** Multiple DB read replicas if Redis misses.
- **CDN for 301 Redirects:** Configure the CDN to cache the redirect response itself!

### Deep Dive 3: How does the system handle a single server failure?
- API Servers are stateless → LB just routes to another server.
- Redis → Use Redis Cluster (multi-node, auto-failover).
- Database → Primary-Replica with automatic failover.
- KGS → Run 2 instances. Each grabs half the pre-generated keys.

---

## Phase 7: Wrap-Up (4 min)

### Discuss Bottlenecks
- "The KGS could become a bottleneck if we run out of pre-generated keys during peak."
- "If Redis goes down, we fall back to DB, which would increase latency to ~50ms."

### Discuss Monitoring
- "I would set up Grafana dashboards tracking: QPS, Cache Hit Rate, P99 Latency, Error Rate. Alert on any anomaly."

### Discuss Future Improvements
- "We could add an ML-based spam detection layer."
- "We could implement a rate limiter (Token Bucket) to prevent API abuse."

---

## 🏆 Common Mistakes to Avoid

| ❌ Mistake | ✅ What to Do Instead |
|---|---|
| Jumping straight into architecture | Always start with Requirements + Estimation |
| Over-engineering (adding ML, Kafka, etc. for a simple system) | Design for the stated scale. Don't add complexity you can't justify. |
| Ignoring non-functional requirements | Always discuss Availability vs Consistency trade-offs |
| Designing a single-server system | Always show horizontal scaling, LB, and redundancy |
| Not drawing a diagram | The diagram IS your answer. Talk while drawing. |
| Giving a one-size-fits-all DB answer | Always justify SQL vs NoSQL based on the access pattern |
