# Chapter 1: Track Contents & Fundamentals

**Asked in:** VMware Inc, Housing.com, +1

## 📊 Visual Flowchart

![System Design Fundamentals Flowchart](./images/fundamentals_flowchart.png)

## Fundamentals: 4 Notes

### Note 1: What is System Design?
System Design is the process of defining the architecture, modules, interfaces, and data for a system to satisfy specified requirements. At a high level (HLD), it involves making decisions about databases, load balancers, messaging queues, and overall infrastructure scaling.

### Note 2: Vertical vs Horizontal Scaling
- **Vertical Scaling (Scale UP):** Adding more power (CPU, RAM) to an existing machine.
  - *Pros:* Easy to implement, no code changes.
  - *Cons:* Hard limit (can only get so big), single point of failure, expensive.
- **Horizontal Scaling (Scale OUT):** Adding more machines to your pool of resources.
  - *Pros:* Infinite scale, high availability, cheaper commodity hardware.
  - *Cons:* Requires load balancing, complex data consistency, harder to implement.

### Note 3: High Availability (HA) & Single Point of Failure (SPOF)
- **HA:** The system is continuously operational for a desirably long period (measured in "nines", e.g., 99.999% uptime).
- **SPOF:** A part of a system that, if it fails, will stop the entire system from working. System design aims to eliminate SPOFs through redundancy.

### Note 4: Latency vs. Throughput
- **Latency:** The time it takes for a single data packet or request to go from source to destination (measured in ms). *How fast is it?*
- **Throughput:** The amount of data or number of requests processed within a specific time frame (e.g., Requests Per Second - RPS). *How much volume can it handle?*

---

## Interview Problems: 5 Problems

### Problem 1: Estimate the storage required for Twitter for 5 years. (Capacity Estimation)
**Solution Walkthrough:**
1. Assume 500M Daily Active Users (DAU).
2. Assume each user sends 2 tweets a day. Total = 1 Billion tweets/day.
3. Size of a tweet: Text (140 bytes) + Metadata (50 bytes) = ~200 bytes.
4. Total size per day = 1B * 200 bytes = 200 GB/day.
5. In 5 years (1825 days): 200 GB * 1825 = ~365 TB.
*Add multiplier for media (images/video) if asked.*

### Problem 2: How do you identify a Single Point of Failure (SPOF) in an architecture diagram?
**Solution:** Look for any component that only has "1" instance. If there is only 1 application server, 1 master database, or 1 network switch, it is a SPOF. To fix it, you add redundancy (Replica databases, multiple app servers behind a load balancer).

### Problem 3: A system has 500ms latency but high throughput. Describe a scenario where this is acceptable.
**Solution:** Batch processing systems (like nightly data warehouses, payroll generation, or asynchronous email marketing campaigns). A human doesn't need an instant response, but processing millions of records efficiently is critical.

### Problem 4: If your application is CPU-bound, which scaling mechanism is better?
**Solution:** Horizontal scaling. If you've optimized the code, a single machine has a hard cap on CPU cores. Spreading the heavy CPU calculation across 10 machines (horizontal) scales much better than buying a single massive server.

### Problem 5: How do you gracefully handle traffic spikes (e.g., Black Friday)?
**Solution:** 
1. **Auto-scaling groups:** Automatically spin up more servers when CPU utilization hits 70%.
2. **Caching:** Serve static/frequently accessed content from RAM (Redis) or CDN to reduce DB load.
3. **Message Queues:** Queue up write requests (like orders) so the database isn't overwhelmed instantly, processing them asynchronously.
