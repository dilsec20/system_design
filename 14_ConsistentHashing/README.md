# Chapter 14: Consistent Hashing

**Asked in:** Zomato

## 📊 Visual Flowchart

![Consistent Hashing Flowchart](./images/consistent_hashing_flowchart.png)

## Consistent Hashing: 2 Notes

### Note 1: The Problem with Traditional Hashing in Distributed Caches
In a simple distributed cache (like heavily used Memcached or Redis setups), you determine which cache server stores a piece of data using modulo hashing: `server_index = hash(key) % N` (where N is the number of servers).
- **The Disaster Scenario:** If a server crashes (N becomes N-1) or you need to scale up to handle Black Friday (N becomes N+1), the entire mathematical formula changes. Almost every single key will suddenly hash to a completly different server index.
  - *Result:* Massive, instantaneous cache misses across the entire system. The database is suddenly flooded with queries to regenerate the missing cache data, causing a total system outage.

### Note 2: How Consistent Hashing Solves It
Consistent Hashing replaces the simple modulo operator with a conceptual "Hash Ring".
1. Both the **data keys** AND the **server IPs** are run through a standard hash function (like MD5 or SHA-1) and placed onto this circular ring (values from 0 to $2^{32}-1$).
2. To find which server holds a piece of data, you find the key's location on the ring and walk clockwise until you hit the first server node.
- **The Magic:** When you add or remove a server, only the data keys located *between* the new server and the previous server are affected. All other keys remain exactly where they were. Instead of migrating 90% of the data, you only migrate $K/N$ data (K = total keys, N = total nodes).

---

## Interview Problems: 2 Problems

### Problem 1: What is the "Uneven Distribution" problem in Consistent Hashing, and how do you solve it?
**Solution:**
If you only have 3 cache servers, and you randomly hash their IDs onto a massive 32-bit ring, they might clump together in one small quarter of the ring. This means Server 3 (the one immediately following the massive empty gap) will be responsible for 90% of the keys, while Server 1 and 2 sit mostly idle.

**The Solution: Virtual Nodes (VNodes).**
Instead of mapping a physical server *once* onto the ring, you map it hundreds of times using varied labels (e.g., `Server1_A`, `Server1_B`, `Server1_C`). 
If each of your 3 physical servers has 100 virtual nodes randomly scattered across the ring, the ownership of the ring becomes highly uniform. When a physical server is added or removed, the load is re-distributed evenly across all remaining servers in the system, rather than devastating just a single adjacent node.

### Problem 2: Given a scenario where caching is critical, how does a Load Balancer utilize Consistent Hashing?
**Solution:**
A load balancer can use Consistent Hashing to route traffic based on a specific attribute of the request, such as the `Client IP` or a `Session ID`.
If the LB uses Consistent Hashing on the IP address, it guarantees that User A will ALWAYS hit App Server A. If App Server B crashes, User A is entirely unaffected. If a new App Server D is spun up, User A is almost entirely unaffected (only a tiny percentage of all users will be re-routed to the new server D). This is the best way to maintain session stickiness across a dynamic, auto-scaling cluster.
