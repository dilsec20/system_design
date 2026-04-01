# Chapter 6: P2P Networks and Proxies

**Asked in:** Airtel, Credflow

## 📊 Visual Flowchart

![P2P Networks & Proxies Flowchart](./images/p2p_proxies_flowchart.png)

## P2P Networks and Proxies: 4 Notes

### Note 1: Proxy Servers (Forward Proxy)
A Forward Proxy is a server that sits between a group of client machines and the internet. When a client wants to access a website (e.g., google.com), the request goes to the proxy first. The proxy then makes the request to google.com on behalf of the client and returns the result.
- **Why use it?** 
  - To bypass corporate firewalls or geo-restrictions (VPNs are a type of forward proxy).
  - To cache frequently accessed external resources to save bandwidth.
  - To filter content (e.g., schools blocking certain domains).

### Note 2: Reverse Proxy Servers
A Reverse Proxy sits behind the firewall in a private network and directs client requests to the appropriate backend server. The client has no idea it is communicating with a proxy; it thinks the proxy *is* the web server.
- **Why use it?**
  - **Load Balancing:** (NGINX/HAProxy acting as a reverse proxy).
  - **Security:** Hides the identity and structure of the backend servers.
  - **SSL Termination:** Offloads the computational heavy lifting of encrypting/decrypting HTTPS traffic away from the application servers.
  - **Compression and Caching:** The proxy can compress responses (Gzip/Brotli) before sending them over the wire to save bandwidth.

### Note 3: Peer-to-Peer (P2P) Architecture
In P2P networks, all nodes (peers) act as both clients and servers. There is no central authority managing the data. 
- **Decentralized:** No SPOF. 
- **Scalability:** The system's capacity actually *increases* as more users join because every new user brings additional processing power and bandwidth (e.g., BitTorrent).

### Note 4: Distributed Hash Tables (DHT)
A vital concept in P2P networks. Since there's no central server, how do you find which peer has the file you want? A DHT (like Chord or Kademlia) maps "keys" to specific "peers" in the network in a highly decentralized way, allowing any peer to find the location of any piece of data efficiently ($O(\log N)$ hops).

---

## Interview Problems: 6 Problems

### Problem 1: How does a Reverse Proxy help with Security and SSL?
**Solution:**
A reverse proxy acts as an impenetrable shield. External traffic only ever touches the proxy (e.g., NGINX). The proxy terminates the external SSL connection using the company's private key. It then establishes a standard, unencrypted HTTP connection to the highly protected internal application servers. This isolates the app servers from external threats and saves them from the CPU cost of encryption.

### Problem 2: Describe a scenario where a Forward Proxy is harmful.
**Solution:**
When the proxy becomes a bottleneck. If a company of 10,000 employees forces all web traffic through a single, under-powered proxy server for logging and caching, internet access will become excruciatingly slow for everyone. It introduces a massive Single Point of Failure.

### Problem 3: How does BitTorrent (a P2P protocol) distribute a massive 10GB file so efficiently?
**Solution:**
Instead of one central server trying to upload a 10GB file 50,000 times (which would crash its bandwidth), BitTorrent splits the 10GB file into tiny pieces (e.g., 256KB blocks). When User A downloads Block 1, User A immediately acts as a "Server" and starts uploading Block 1 to User B, even while User A is still downloading Block 2 from the original source. This is the "Swarm" effect.

### Problem 4: What is the main disadvantage of a purely decentralized P2P network (like Gnutella v1)?
**Solution:**
**Query Flooding.** To find a file, a node had to send a broadcast message to all its neighbors, who then broadcasted it to all their neighbors. This caused network traffic to increase exponentially, overwhelming the network and making it practically unscalable beyond a certain size. (This is why modern P2P uses DHTs or Supernodes).

### Problem 5: How does NGINX work so efficiently as a reverse proxy compared to Apache?
**Solution:**
NGINX uses an **event-driven, asynchronous, non-blocking** architecture. Instead of spinning up a heavy OS thread for every single concurrent connection (which consumes massive RAM and hits limits quickly), NGINX handles thousands of connections in a single thread by using an event loop (epoll/kqueue). It just parks the connection when it's waiting for I/O and moves on to the next one instantly.

### Problem 6: Can a Load Balancer function as a Reverse Proxy, and vice versa?
**Solution:** Yes. The terms are often used interchangeably today. NGINX and HAProxy are technically Reverse Proxies, but their primary configuration involves distributing traffic across a pool of upstream servers, effectively making them Load Balancers. However, an L4 Load Balancer (like AWS NLB) is *not* a reverse proxy, because it doesn't terminate the connection; it just forwards routing packets at the TCP layer.
