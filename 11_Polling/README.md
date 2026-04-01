# Chapter 11: Polling

**Asked in:** Adobe, JUSPAY, +1

## 📊 Visual Flowchart

![Polling, Long Polling & WebSockets Flowchart](./images/polling_flowchart.png)

## Polling: 3 Notes

### Note 1: Standard (Short) Polling
In standard polling, the client repeatedly sends requests to the server at fixed intervals (e.g., every 5 seconds) asking, "Do you have new data?".
- **Pros:** Extremely simple to implement on both the client and server side. Uses standard HTTP requests.
- **Cons:** Extremely inefficient. If data only updates once an hour, the client will send 720 useless HTTP requests, wasting massive amounts of server CPU, bandwidth, and battery life on mobile devices.

### Note 2: Long Polling
A massive improvement over short polling. The client sends a request asking for data. If the server has no new data, it *holds onto the connection* (leaves it open) until new data arrives or a timeout occurs. Once the server responds (either with data or a timeout), the client immediately sends a new long-polling request.
- **Pros:** Drastically reduces the number of empty HTTP requests compared to short polling. Gives near real-time updates.
- **Cons:** Holding open thousands of idle connections consumes severe memory and file descriptors on the server. If the server crashes, all those connections are destroyed and clients must frantically reconnect simultaneously (causing a Thundering Herd).

### Note 3: WebSockets
A persistent, full-duplex communication channel over a single TCP connection. Once the hand-shake is complete, both the client and the server can push raw data (no HTTP headers) to each other instantly at any time.
- **Pros:** The most efficient way to achieve true real-time, low-latency communication (e.g., multiplayer gaming, live chat).
- **Cons:** Very complex to scale. Since connections are stateful and long-lived, traditional load balancers struggle to distribute traffic evenly over time. If Server A crashes, 10,000 WebSocket connections drop.

---

## Interview Problems: 6 Problems

### Problem 1: In what specific scenario is Short Polling actually better than Long Polling or WebSockets?
**Solution:**
When the data changes incredibly rapidly and consistently, *faster* than the polling interval. For example, a global CPU dashboard metric that updates every 50ms. If you use Long Polling or WebSockets, the server will constantly fire thousands of immediate responses or events per second, overwhelming the client. By simply Short Polling every 1 second, the client controls its own rate and batches the updates safely.

### Problem 2: How do you scale a WebSocket server architecture?
**Solution:**
Because WebSocket connections are persistent, you cannot use simple Round-Robin load balancing.
1. Use a highly efficient proxy like HAProxy or NGINX configured for long-lived connections.
2. The core problem is cross-server communication. If User A (on Server 1) sends a chat message to User B (on Server 2), Server 1 must tell Server 2. You solve this by introducing a **Pub/Sub system (like Redis Pub/Sub or Kafka)**. All WebSocket servers publish their messages to Redis, and all servers subscribe. When Server 1 publishes a message, Server 2 receives it from Redis and instantly pushes it down the open WebSocket connection to User B.

### Problem 3: What are Server-Sent Events (SSE) and when are they preferable to WebSockets?
**Solution:**
SSE establishes a single, unidirectional connection between the server and the client. The server can push data to the client repeatedly, but the client cannot push data back over that same channel (it must use a standard POST request).
*When to use:* Stock tickers, live sports scores, or Twitter feeds. If 99% of the traffic is Server $\rightarrow$ Client, SSE is vastly simpler to implement than WebSockets because it relies entirely on standard HTTP and is natively supported by modern browsers without requiring heavy 3rd-party libraries (like Socket.io).

### Problem 4: Describe the 'Connection Limit' problem with Long Polling and WebSockets.
**Solution:**
Operating systems (Linux) represent network connections as "File Descriptors" (FDs). By default, a single server only allows a few thousand open file descriptors. If you have 100,000 users connecting via Long Polling, the server runs out of FDs and crashes or rejects connections (the "C10K problem").
*Fix:* You must vertically scale the OS limits (e.g., `ulimit -n 1000000`) and use highly optimized, asynchronous, event-loop driven frameworks (Node.js, Go, Netty, NGINX) instead of thread-per-connection models (old Apache/Tomcat).

### Problem 5: How does HTTP/2 mitigate the downsides of frequent short polling?
**Solution:**
HTTP/1.1 requires establishing a new, heavy TCP connection (and usually incredibly slow SSL/TLS handshakes) for every short polling request if Keep-Alive drops. 
HTTP/2 uses **Multiplexing**. It opens exactly one TCP connection and leaves it open forever. Thousands of short polling requests and responses can stream over that single connection simultaneously without establishing new handshakes, drastically lowering the overhead of polling.

### Problem 6: Why do WebSockets use a Ping/Pong frame mechanism?
**Solution:**
Because the TCP connection stays open indefinitely, intermediary firewalls, load balancers, or proxies (and even the OS itself) might think the idle connection is "dead" and forcefully close it to save resources. WebSockets continuously send lightweight Ping/Pong frames (heartbeats) between the client and server solely to say, "Hey, don't close this connection, we are still using it."
