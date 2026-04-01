# Chapter 3: Scaling and Distributed Systems

**Asked in:** Facebook, Microsoft, +1

## 📊 Visual Flowchart

![Scaling & Distributed Systems Flowchart](./images/scaling_distributed_flowchart.png)

## Scaling and Distributed Systems: 3 Notes

### Note 1: Distributed Systems Characteristics
A distributed system is a collection of independent computers that appear to its users as a single coherent system. 
- **Concurrency:** Multiple users access the system simultaneously.
- **No Global Clock:** Ordering of events is incredibly difficult. We rely on vector clocks or logical clocks rather than absolute timestamps.
- **Independent Failures:** A node can fail (crash), a network partition can occur (node is alive but unreachable), and the rest of the system must continue functioning.

### Note 2: Scaling Databases
When a single database server hits its limit, scaling becomes complex:
- **Master-Slave Replication:** Writes go to a primary (Master) node. Reads go to multiple read-only secondary (Slave) nodes. Excellent for read-heavy applications, but suffers from replication lag (eventual consistency).
- **Master-Master (Peer-to-Peer):** Reads and writes can go to any node. Extremely complex conflict resolution.
- **Sharding (Partitioning):** Splitting the database horizontally across multiple servers based on a key (e.g., UserID 0-1000 on DB1, UserID 1001-2000 on DB2).

### Note 3: Availability vs Consistency (CAP Setup)
When designing distributed systems, you cannot have a system that guarantees 100% Availability and 100% Strict Consistency during a network partition.
- **Strong Consistency:** After a write completes, any subsequent read MUST return that updated value. Requires synchronous replication (blocks until all nodes acknowledge the write), causing high latency.
- **Eventual Consistency:** A read might return stale data immediately after a write, but eventually, all nodes will converge to the latest value. Allows for much higher availability and lower latency.

---

## Interview Problems: 5 Problems

### Problem 1: Design a Unique ID Generator in a Distributed Environment (like Twitter Snowflake).
**Solution:**
A single auto-incrementing database ID doesn't scale horizontally. Use a 64-bit combination approach (Snowflake):
- 1 bit sign (unused, set to 0 to keep it positive)
- 41 bits for Timestamp (ms since a custom epoch, gives ~69 years). Ensures IDs are sortable by time.
- 10 bits for Node/Machine ID (allows 1024 different generator machines).
- 12 bits for Sequence Number (handles concurrent requests in the *same* millisecond on the *same* node, resetting every ms).

### Problem 2: How do you handle clock synchronization across thousands of servers?
**Solution:**
You can never trust absolute computer clocks in a distributed system because of clock drift and NTP synchronization delays. Instead of wall-clock time, you use **Logical Clocks (Lamport Timestamps)** or **Vector Clocks** to establish a causal ordering of events (e.g., Event A happened *before* Event B).

### Problem 3: Explain the "Thundering Herd" problem and how to mitigate it.
**Solution:**
When an expensive request (like rendering a complex database query) expires from the cache, thousands of simultaneous requests all realize it's gone and hit the database at the exact same time, causing the database to crash.
*Mitigation:* Use mutex locks/distributed locks so only the *first* request queries the database and populates the cache. The other requests wait. Alternatively, use cache invalidation in the background before the TTL expires.

### Problem 4: How does a Leader Election algorithm work (e.g., Raft or Paxos)?
**Solution:**
In a distributed cluster of replicated nodes, one node must act as the primary (Leader) to accept writes. If it dies, the remaining nodes hold an "election".
Nodes send heartbeats. If a follower stops receiving heartbeats, it becomes a candidate and requests votes. It needs a majority (quorum) to become the new leader. This prevents "split-brain" scenarios.

### Problem 5: What is a Split-Brain scenario? How do you prevent it?
**Solution:**
Split-Brain occurs in a cluster when the network partition completely breaks communication between two halves of the cluster. Both halves think the other is dead, so they both elect a new Leader and start accepting conflicting writes.
*Prevention:* Always use an odd number of total nodes (3, 5, 7) and require a strict majority quorum to elect a leader. If a 5-node cluster splits into [3] and [2], only the 3-node partition can achieve a majority and continue operating. The 2-node group halts.
