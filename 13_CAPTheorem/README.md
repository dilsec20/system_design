# Chapter 13: CAP Theorem

**Asked in:** Bajaj Electricals Ltd, DRDO (Ministry of Defence, Govt. of India)

## 📊 Visual Flowchart

![CAP Theorem Flowchart](./images/cap_theorem_flowchart.png)

## CAP Theorem: 2 Notes

### Note 1: The Definition of CAP
The CAP theorem (Brewer's Theorem) states that it is impossible for a distributed data store to simultaneously provide more than two out of the following three guarantees:
1. **Consistency (C):** Every read receives the most recent write or an error. If a user updates their profile, any subsequent read by *any* user from *any* node will return the updated profile.
2. **Availability (A):** Every request receives a (non-error) response, without the guarantee that it contains the most recent write. The system is always up.
3. **Partition Tolerance (P):** The system continues to operate despite an arbitrary number of messages being dropped (or delayed) by the network between nodes.

### Note 2: Picking Two (CA vs CP vs AP)
In distributed systems spread across a network, **Network Partitions (P) are unavoidable**. Cables get cut, routers fail. Therefore, you *must* always choose P. That leaves you to decide between:
- **CP (Consistency + Partition Tolerance):** If the network breaks, the system chooses to return an Error (sacrificing Availability) rather than risk serving stale or incorrect data. Examples: Traditional Relational Databases (if the Master goes down), MongoDB, Redis, HBase, Zookeeper.
- **AP (Availability + Partition Tolerance):** If the network breaks, the system will serve the user *something* (sacrificing Consistency), even if it's outdated data, because keeping the system online is more important. Examples: Amazon DynamoDB, Apache Cassandra, CouchDB.

*(Note: **CA** systems can only exist if there is no network partition, which basically means it's a single-node system running on one physical machine, not a distributed system).*

---

## Interview Problems: 2 Problems

### Problem 1: In what real-world scenarios must you strictly enforce a CP system?
**Solution:**
Financial applications and transactional systems absolutely require CP. 
If an ATM network experiences a partition (loses connection to the central bank), it *must* reject a user trying to withdraw $500 (sacrifice Availability). If the ATM was an AP system, it would let the user withdraw the money locally, and when the partition healed, the bank might realize the user only had $10 in their account, resulting in catastrophic business logic errors.

### Problem 2: Amazon's Shopping Cart system uses an AP architecture (DynamoDB). Why is this better for them than a CP system?
**Solution:**
For e-commerce giants, **Availability** directly equals revenue. If Amazon's shopping cart goes down (sacrifices Availability) for just 10 minutes, they lose millions of dollars.
By choosing an AP system, if the network partitions, a user can *always* add items to their cart (it's always Available). 
However, it sacrifices strict Consistency—if the user adds a book to their cart on their phone (Node A), then immediately opens their laptop (hitting Node B), the laptop might temporarily not show the book in the cart (Eventual Consistency). 
Amazon is willing to accept this minor, temporary user confusion (and handle conflict resolution during checkout) rather than completely blocking the user from shopping.
