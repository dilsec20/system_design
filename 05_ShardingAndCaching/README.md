# Chapter 5: Sharding and Caching

**Asked in:** JUSPAY, Accolite, +1

## 📊 Visual Flowchart

![Sharding & Caching Strategies Flowchart](./images/sharding_caching_flowchart.png)

## Sharding and Caching: 4 Notes

### Note 1: Database Sharding (Horizontal Partitioning)
Sharding is a method of distributing a single dataset across multiple databases (shards), which can then be stored on multiple machines. This allows a database to scale horizontally indefinitely.
- **Key-based Sharding (Hash Partitioning):** You take an attribute (e.g., `user_id`), run it through a hash function `% N` (where N is the number of shards), and place the data in that shard. 
  - *Pros:* Even distribution.
  - *Cons:* Adding new shards requires massive data re-shuffling (mitigated by Consistent Hashing).
- **Range-based Sharding:** Data is split based on a range (e.g., Users A-M go to Shard 1, N-Z go to Shard 2).
  - *Pros:* Simple to implement.
  - *Cons:* High risk of uneven data distribution (hotspots).
- **Directory-based Sharding:** A lookup table (Directory Service) maintains a mapping of which key belongs to which shard.

### Note 2: Caching Fundamentals
Caching is storing copies of frequently accessed data in a temporary storage location (usually very fast RAM) so that future requests can be served much faster than querying the primary data store (database) or re-computing the result.

**Cache Eviction Policies:**
- **LRU (Least Recently Used):** Discards the least recently used items first. The most common and effective general-purpose algorithm.
- **LFU (Least Frequently Used):** Discards the items that are used least often, regardless of how recently they were used.
- **FIFO (First In First Out):** Evicts the oldest items in the cache.

### Note 3: Cache Invalidation Strategies
Keeping the cache and the Database synchronized is notoriously difficult.
- **Write-Through Cache:** Data is written to the cache AND the database simultaneously.
  - *Pros:* High data consistency.
  - *Cons:* Slower writes (wait for 2 operations).
- **Write-Around Cache:** Data is written directly to the Database, bypassing the cache. Read requests first check the cache, miss, fetch from DB, and then populate the cache.
  - *Pros:* Reduces cache churn for data that might not be read immediately.
- **Write-Back Cache:** Data is written ONLY to the cache, with the client immediately getting a success response. The cache asynchronously flushes to the DB later.
  - *Pros:* Extremely fast writes and high throughput.
  - *Cons:* High risk of data loss if the cache node crashes before flushing.

### Note 4: Content Delivery Networks (CDNs)
A specialized form of caching. CDNs are globally distributed networks of proxy servers that cache static assets (images, videos, CSS/JS files) physically closer to users. Example: A user in Japan downloading an image originally hosted in New York will be served the image from an Edge Node in Tokyo, drastically reducing latency.

---

## Interview Problems: 6 Problems

### Problem 1: What are the drawbacks of Sharding a database?
**Solution:**
1. **Joins Across Shards:** Joins are incredibly slow or impossible across different physical machines. Data must be duplicated (denormalized) to avoid this.
2. **Data Hotspots / Celebrity Problem:** If Katy Perry's profile is on Shard 4, Shard 4 will receive 10,000x more traffic than other shards, nullifying the benefits of sharding.
3. **Complex Transactions:** ACID transactions involving multiple rows on different shards are very complex (requiring 2-Phase Commits).
4. **Resharding:** Adding or removing shards requires significant downtime or complex live-migration tools.

### Problem 2: When shouldn't you use a Cache?
**Solution:**
1. If the data changes very frequently and absolute consistency is required (e.g., stock market prices, bank account balances). Reading stale data here is unacceptable.
2. If the operation is not read-heavy. If an endpoint writes 99 times and reads 1 time, managing a cache is overhead for no benefit.

### Problem 3: Explain the Cache Stampede (Thundering Herd) problem.
**Solution:**
Occurs when a highly popular cached item expires, and simultaneously, thousands of requests hit the system. All of them see a cache miss and all of them immediately query the heavy backend database to regenerate the data, crushing the DB.
*Mitigation:* Use locks so that only one thread queries the DB and repopulates the cache while the others wait, or use probabilistic early expiration.

### Problem 4: How would you implement an LRU Cache? (Data Structures)
**Solution:**
You need two data structures:
1. **Doubly Linked List:** Stores the actual keys/values. The "head" is the most recently used, and the "tail" is the least recently used. It allows $O(1)$ removal and addition to the ends.
2. **Hash Map:** Maps the `Key` to the specific `Pointer/Node` in the Linked List. This allows checking if an item exists and retrieving it in $O(1)$ time without traversing the list.

### Problem 5: Describe a scenario where a Write-Back cache is the best choice despite the risk of data loss.
**Solution:**
High-volume, low-criticality analytics tracking (e.g., counting YouTube video views or tracking button clicks). If 10,000 people click a button in 1 second, doing 10,000 DB writes will crash the system. 
Instead, write them to a fast `Redis` cache. If the node crashes and you lose 50 views out of 10 million, the business impact is zero, but the performance gain is massive.

### Problem 6: What is the difference between a Local Cache and a Global (Distributed) Cache?
**Solution:**
- **Local (In-Memory) Cache:** Native memory (Java Heap/C++ std::map) directly on the Application Server. Extremely fast (nanoseconds).
  - *Problem:* If you have 5 App Servers, their caches aren't synchronized. Server 1 might hold updated data while Server 2 holds stale data.
- **Global / Distributed Cache:** An external, standalone service (like Redis or Memcached). Slightly slower due to network hops (milliseconds), but all 5 App Servers share the exact same synchronized state.
