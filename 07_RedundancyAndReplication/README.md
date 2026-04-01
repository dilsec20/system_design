# Chapter 7: Redundancy and Replication

**Asked in:** Adobe, Google Inc, +1

## 📊 Visual Flowchart

![Redundancy & Replication Flowchart](./images/redundancy_replication_flowchart.png)

## Redundancy and Replication: 2 Notes

### Note 1: What is Redundancy?
Redundancy is the duplication of critical components or functions of a system with the intention of increasing reliability of the system, usually in the form of a backup or fail-safe. If one server goes down, another takes its place, eliminating Single Points of Failure (SPOF).
- **Active-Active Redundancy:** Both the main server and the redundant server are actively handling traffic simultaneously. Requires a load balancer.
- **Active-Passive Redundancy:** The redundant server sits idle (hot standby) and only takes over traffic if the primary server fails (requires failing over a Virtual IP).

### Note 2: What is Data Replication?
Replication means storing the exact same data on multiple database nodes (servers) to improve data availability, accessibility, and fault tolerance.
- **Synchronous Replication:** A database write transaction is not considered complete until all replica nodes acknowledge they have saved the data. Guarantees absolute consistency, but introduces massive latency.
- **Asynchronous Replication:** The primary database acknowledges the write to the client immediately, then replicates the data to the secondary nodes in the background. Extremely fast, but risks data loss if the primary crashes before the background replication finishes.

---

## Interview Problems: 3 Problems

### Problem 1: Describe the Master-Slave (Primary-Replica) Replication architecture.
**Solution:**
In a classic Primary-Replica setup:
1. **Writes:** All write operations (INSERT, UPDATE, DELETE) must go to the single Primary node. This ensures a single source of truth and prevents conflicts.
2. **Reads:** Read operations (SELECT) can go to the Primary node, but are usually load-balanced across multiple Replica nodes to scale read capacity.
3. The Primary node asynchronously streams its Replication Log (binlog in MySQL, WAL in PostgreSQL) to the Replicas so they can update themselves.

### Problem 2: What are the main drawbacks of standard Master-Slave replication?
**Solution:**
1. **Replication Lag:** Because replication is usually asynchronous, if a user updates their profile picture (write to Master) and immediately reloads the page (read from Replica), they might see their old picture for a few milliseconds until the Replica catches up.
2. **Master Failover:** If the Master node dies, the system suddenly becomes read-only. A complex automated system must detect the failure, promote a Replica to become the new Master, and redirect traffic, which can take seconds or minutes.

### Problem 3: Explain the concepts of Quorum and Vector Clocks in a Leaderless (Master-Master) architecture like DynamoDB or Cassandra.
**Solution:**
In a leaderless system, any node can accept a write. To ensure data consistency without a central leader:
1. **Quorum:** You must configure $N$ (replication factor), $W$ (write nodes) and $R$ (read nodes). To guarantee strong consistency, you enforce $W + R > N$. If you replicate data to 3 nodes ($N=3$), require 2 nodes to acknowledge a write ($W=2$), and require 2 nodes to respond to a read ($R=2$), then at least one read node is guaranteed to have the most recent written data.
2. **Vector Clocks:** If two users update the same item simultaneously on different nodes, vector clocks ($[NodeA:2, NodeB:1]$) are used to detect the conflict. The application must then resolve the conflict (e.g., "last write wins" or merging carts).
