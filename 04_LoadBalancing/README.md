# Chapter 4: Load Balancing

**Asked in:** Amazon, Twitter, +1

## 📊 Visual Flowchart

![Load Balancing Architecture Flowchart](./images/load_balancing_flowchart.png)

## Load Balancing: 2 Notes

### Note 1: What is a Load Balancer (LB)?
A Load Balancer is a critical component in distributed systems that acts as a traffic cop. It sits in front of your servers and routes client requests across all servers capable of fulfilling those requests in a manner that maximizes speed and capacity utilization and ensures that no one server is overworked (which could degrade performance).
If a single server goes down, the load balancer redirects traffic to the remaining online servers. When a new server is added to the server group, the load balancer automatically starts to send requests to it.

**Types of LBs:**
- **Hardware LBs:** Physical appliances. Very fast, very expensive.
- **Software LBs:** Software installed on commodity servers (e.g., HAProxy, NGINX). More flexible, cheaper, dominant in cloud environments.

### Note 2: Layer 4 vs Layer 7 Load Balancing
- **Layer 4 (Transport Layer):** Makes routing decisions based ONLY on IP and port (e.g., TCP/UDP). It does not look inside the packet (at the HTTP headers or payload). It is extremely fast. Example: AWS Network Load Balancer (NLB).
- **Layer 7 (Application Layer):** Inspects the content of the request (HTTP headers, cookies, URL path). Allows for much smarter routing (e.g., routing `/api/users` traffic to Server A, and `/api/payments` traffic to Server B). Slightly slower due to packet inspection. Example: AWS Application Load Balancer (ALB).

---

## Interview Problems: 4 Problems

### Problem 1: Describe the common Load Balancing Algorithms.
**Solution:**
1. **Round Robin:** Simplest. Sends request 1 to Server A, request 2 to Server B, request 3 to Server C, then back to A. Good when servers have equal specs.
2. **Weighted Round Robin:** Assigns a "weight" to servers based on their capacity. A powerful server gets weight=5 (receives 5 requests) before a weak server with weight=1 receives 1 request.
3. **Least Connections:** Routes the new request to the server with the fewest active connections. Excellent for long-lived connections (like WebSockets or heavy DB queries).
4. **IP Hash:** Computes a hash of the client's IP address and uses it to determine which server gets the request. Ensures that a specific client always hits the exact same server (sticky sessions).

### Problem 2: How do you handle "Sticky Sessions" when using a Round Robin load balancer?
**Solution:**
If your application stores user session data *in memory* on a specific server (e.g., Server A knows the user is logged in, but Server B does not), you have a problem if the LB routes the user's next request to Server B. This is solved by:
1. **Sticky Sessions (Session Affinity):** The LB injects a cookie into the user's browser tying them to Server A. All future requests with that cookie go to Server A. (Downside: Uneven load if one user is very active).
2. **Better solution (Decoupling):** Store session state externally in a distributed cache like Redis or Memcached. Now any server can handle any request and just fetch the session state from Redis.

### Problem 3: What happens if the Load Balancer itself fails? How do you prevent the LB from being a SPOF?
**Solution:**
To prevent the LB from being a Single Point of Failure, you must deploy LBs in an **Active-Passive** or **Active-Active** cluster configuration.
- **Active-Passive (Hot Standby):** Two LBs share a Virtual IP address (VIP). Only the Active LB handles traffic. They constantly send heartbeats to each other. If the Active dies, the Passive LB detects the missed heartbeats, immediately takes over the VIP, and starts routing traffic dynamically. (Often implemented using keepalived/VRRP).

### Problem 4: Explain Global Server Load Balancing (GSLB) vs Traditional Server Load Balancing (SLB).
**Solution:**
Traditional SLB handles traffic *within a single data center* (distributing load across a rack of servers). 
GSLB (often implemented via intelligent DNS resolution, like AWS Route 53) distributes traffic *across multiple geographical data centers*. When a user types `google.com`, the GSLB routes them to the US-East data center or the EU-West data center based on:
1. The user's geo-location (closest physically).
2. Latency metrics.
3. Health checks of the entire data center (if US-East is down, route all traffic to EU-West).
