# Capacity Estimation Cheat Sheet (Back-of-the-Envelope)

**This is a MUST for Google, Meta, and Amazon interviews. They will ask you to estimate before designing.**

---

## Quick Reference Numbers (Memorize These!)

### Power of 2 Table
| Power | Exact | Approx |
|---|---|---|
| 2^10 | 1,024 | ~1 Thousand (1 KB) |
| 2^20 | 1,048,576 | ~1 Million (1 MB) |
| 2^30 | 1,073,741,824 | ~1 Billion (1 GB) |
| 2^40 | | ~1 Trillion (1 TB) |

### Common Latencies
| Operation | Latency |
|---|---|
| L1 cache reference | 0.5 ns |
| L2 cache reference | 7 ns |
| RAM reference | 100 ns |
| Read 1 MB from RAM | 250 μs |
| Read 1 MB from SSD | 1 ms |
| Read 1 MB from HDD | 20 ms |
| Send packet SF → NYC roundtrip | 40 ms |
| Send packet SF → London roundtrip | 80 ms |

### Seconds Conversions
| Period | Seconds |
|---|---|
| 1 Day | ~86,400 (~100K) |
| 1 Month | ~2.5 Million |
| 1 Year | ~30 Million |
| 5 Years | ~150 Million |

### Common Data Sizes
| Data | Size |
|---|---|
| A Character (ASCII) | 1 byte |
| A Tweet (140 chars + metadata) | ~500 bytes |
| A Photo (compressed JPEG) | 200 KB |
| A short Video (1 min, 720p) | 10 MB |
| An HD Video (1 min, 1080p) | 50 MB |

---

## Step-by-Step Estimation Framework

### Step 1: Determine Daily Active Users (DAU)
- Twitter: ~500M
- Instagram: ~1B
- WhatsApp: ~2B
- Your own service: **Ask the interviewer!**

### Step 2: Estimate Read/Write Ratio
| System Type | Read:Write | Strategy |
|---|---|---|
| Social Media Feed | 100:1 | Cache, Read Replicas |
| Messaging App | 1:1 | WebSockets, Cassandra |
| E-commerce (Browse) | 200:1 | CDN + Cache |
| Logging/Analytics | 1:100 | Kafka, Write-optimized NoSQL |

### Step 3: Calculate QPS (Queries Per Second)
```
Write QPS = DAU * writes_per_user_per_day / 86,400
Read QPS  = DAU * reads_per_user_per_day / 86,400
Peak QPS  = QPS * 2  (or *5 for spiky services)
```

**Example (Twitter):**
```
DAU = 500M
Writes = 500M * 2 tweets/day = 1B tweets/day
Write QPS = 1B / 86,400 ≈ 12,000 QPS
Peak Write QPS ≈ 24,000 QPS

Reads = 500M * 20 feed loads/day = 10B reads/day
Read QPS = 10B / 86,400 ≈ 115,000 QPS
```

### Step 4: Calculate Storage
```
Storage per day = Daily writes * Size per item
Storage for 5 years = Storage/day * 365 * 5
```

**Example (Twitter text only):**
```
1B tweets/day * 500 bytes = 500 GB/day
5 years = 500GB * 1825 = ~912 TB ≈ 1 PB
```

### Step 5: Calculate Bandwidth
```
Incoming Bandwidth = Write QPS * Size per write
Outgoing Bandwidth = Read QPS * Size per read
```

---

## Practice Problems

### Problem 1: Estimate storage for Instagram for 1 year.
```
DAU: 1B
Photos/user/day: 1 (only some users post, but many are lurking)
Active posters: 10% = 100M
Photos/day: 100M
Photo size: 200 KB average
Storage/day: 100M * 200KB = 20 TB / day
Storage/year: 20 TB * 365 = 7.3 PB / year (just photos!)
```

### Problem 2: How many servers do you need for 100K QPS?
```
A modern single server (with good code): Can handle ~10K-50K QPS
(Depends heavily on the workload: CPU-bound vs I/O-bound)

For 100K QPS (simple reads from cache): ~5-10 servers
For 100K QPS (with heavy DB queries): ~50-100 servers
```

### Problem 3: Estimate bandwidth for YouTube.
```
DAU: 1B
Average video watched/day/user: 5 videos
Average video length: 5 mins = 50 MB at 720p
Total data served/day: 1B * 5 * 50MB = 250 PB / day
Outgoing Bandwidth: 250 PB / 86,400 ≈ 2.9 TB/second (!!)
This is why CDNs are absolutely critical for video services.
```
