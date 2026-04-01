# Chapter 9: Data Partitioning

**Asked in:** Amazon, Disney + Hotstar

## 📊 Visual Flowchart

![Data Partitioning Strategies Flowchart](./images/data_partitioning_flowchart.png)

## Data Partitioning: 2 Notes

### Note 1: What is Data Partitioning?
Data partitioning is a technique used to divide a large logical database into multiple distinct and independent physical entities (partitions) to improve manageability, performance, and availability. It is strongly related to Sharding (which is Horizontal Partitioning).
- **Horizontal Partitioning (Sharding):** Putting different rows into different tables/databases based on a key.
- **Vertical Partitioning:** Putting different columns into different tables. For example, moving a massive, rarely accessed `ProfileBiography` text column into its own table, while keeping `Username` and `PasswordHash` in the heavily queried main table.

### Note 2: Common Partitioning Schemes
- **Hash-Based Partitioning:** Applies a hash function to the partition key (e.g., `hash(user_id) % N`) to determine the partition. Guarantees uniform distribution but makes range queries impossible.
- **Range-Based Partitioning:** Divides data based on a continuous range of values (e.g., `Jan-Mar` in Partition A, `Apr-Jun` in Partition B). Excellent for time-series data but prone to hotspots (e.g., all new data goes only to the "Current Month" partition).
- **List Partitioning:** Each partition is assigned a list of values. For example, routing data based on `Region` (e.g., "US", "Canada" -> Partition 1; "UK", "France" -> Partition 2).

---

## Interview Problems: 4 Problems

### Problem 1: What is the main advantage of Vertical Partitioning?
**Solution:**
It drastically improves I/O performance for specific queries. When the database reads a row from the disk into memory (RAM), it reads the entire row. If an application only needs to verify a user's password, loading a 5MB profile picture stored in the same row wastes massive amounts of memory bandwidth and evicts useful data from the cache. Vertically partitioning the image data into a separate table solves this.

### Problem 2: Describe a scenario where Range-Based Partitioning completely fails.
**Solution:**
A messaging app logs user chats, partitioned by the current date (`2024-10-25`). 
During black Friday, traffic spikes. 100% of the new chat inserts will hit the exact *single* partition serving `2024-10-25`, causing a massive write bottleneck, while the thousands of historical partitions (from previous days) sit completely idle holding 0% of the active read/write load.

### Problem 3: How does Consistent Hashing solve the problem of scaling up a Hash-Partitioned database?
**Solution:**
In standard Hash Partitioning (`hash(key) % N`), if you add a new database node (now N+1), almost every single key will generate a completely different result. You have to migrate 90% of your entire dataset physically to new nodes, causing terrible downtime.
Consistent Hashing places nodes and keys on a conceptual "Hash Ring". When a new node is added to the ring, it only takes ownership of a tiny fraction of the ring from its immediate neighbors, drastically minimizing data migration to $O(K/N)$, where K is the number of keys and N is the number of nodes.

### Problem 4: Explain "Denormalization" in the context of Partitioning.
**Solution:**
In a normalized database, data is split into many tables (e.g., Users, Orders, Products) to avoid redundancy. However, across partitions (shards), SQL JOINs are painfully slow or impossible. 
Denormalization means deliberately adding redundant data (e.g., saving the `User's Name` directly inside the `Orders` partitioned table) so that a query can fetch all necessary details from a single shard without needing an impossible cross-shard JOIN.
