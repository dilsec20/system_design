# Chapter 2: Network and Architecture

**Asked in:** Amazon, Credflow, +1

## 📊 Visual Flowchart

![Network & Architecture Flowchart](./images/network_architecture_flowchart.png)

## Network and Architecture: 3 Notes

### Note 1: ISO/OSI Network Model
A conceptual framework used to understand and describe how different network protocols interact to transmit data.
- **Layer 7 (Application):** End-user layer (HTTP, FTP, SSH, DNS).
- **Layer 6 (Presentation):** Syntax layer (SSL, TLS, JPEG).
- **Layer 5 (Session):** Sync & send to ports (APIs, Sockets).
- **Layer 4 (Transport):** End-to-end connections (TCP, UDP).
- **Layer 3 (Network):** Packets (IP, ICMP, IPSec).
- **Layer 2 (Data Link):** Frames (Ethernet, MAC).
- **Layer 1 (Physical):** Physical structure (Coax, Fiber, Wireless).

### Note 2: TCP (Transmission Control Protocol) vs UDP (User Datagram Protocol)
- **TCP:** Connection-oriented (3-way handshake). Guarantees ordered, reliable delivery of packets. Handles flow control and congestion. Used in HTTP, SSH, FTP, SMTP.
- **UDP:** Connectionless. "Fire and forget." Does not guarantee delivery or order, but it is vastly faster and has lower overhead. Used for live video streaming, VOIP (Discord), online multiplayer games.

### Note 3: Client-Server Architecture vs Peer-to-Peer
- **Client-Server:** Centralized system where clients request resources/data from a central server. Easier to manage, secure, and update, but SPOF and scalable horizontally only to an extent.
- **Peer-to-Peer (P2P):** Decentralized network where every node is both a client and a server. Highly resilient, scales naturally as more users join (BitTorrent, Blockchain).

---

## Interview Problems: 9 Problems

### Problem 1: Describe what happens when you type `google.com` into your browser.
**Solution:**
1. Browser checks its cache for the DNS IP. Then OS cache, router cache, ISP cache.
2. If not found, ISP initiates a DNS query to find the IP address of google.com.
3. Browser initiates a TCP connection with the server (3-way handshake: SYN, SYN-ACK, ACK).
4. Browser sends an HTTP Request to the server.
5. Server processes the request and sends back an HTTP Response (HTML).
6. Browser renders HTML.

### Problem 2: Why do video streaming services use UDP instead of TCP? What happens if packet loss occurs?
**Solution:** UDP is faster and eliminates the heavy overhead of establishing a connection and acknowledging packets. In video streaming, if a packet containing 1 millisecond of audio or one frame of video drops, the user experiences a tiny artifact/glitch, which is preferable to the stream buffering and halting entirely to wait for a retransmitted TCP packet.

### Problem 3: Explain the concepts of Long-Polling, WebSockets, and Server-Sent Events (SSE).
**Solution:**
- **Long-Polling:** Client requests data from server. Server holds the request open until new data arrives. Then it responds, and the client immediately reconnects.
- **WebSockets:** Full-duplex bidirectional communication channel over a single TCP connection. Best for real-time chat or gaming.
- **SSE:** Unidirectional. Client requests data, and the server continuously streams updates to the client. Good for stock tickers or live scoreboards.

### Problem 4: How does a REST API differ from RPC?
**Solution:** REST is resource-oriented. You use structured URLs (e.g., `/users/123/orders`) and standard HTTP methods (GET, POST, DELETE). RPC (Remote Procedure Call) is action-oriented. You are invoking a function on a remote server as if it were local (e.g., `POST /calculateTax`, `POST /deleteUser`).

### Problem 5: What is the benefit of using HTTP/2 over HTTP/1.1?
**Solution:** HTTP/2 introduces multiplexing (sending multiple concurrent requests over a single TCP connection instead of opening multiple connections), header compression (HPACK), and Server Push. This drastically reduces page load latency for applications with many small assets like images.

### Problem 6: Can a client send a UDP packet and get a response?
**Solution:** Yes. While UDP is connectionless, the datagram contains the sender's IP and port. The server can simply craft a brand new UDP packet and send it back to that IP/Port combination. (e.g., DNS queries).

### Problem 7: What are the main issues with Microservices Architecture compared to Monolithic?
**Solution:** Operational complexity. You have to handle service discovery, inter-service communication failure (requiring circuit breakers), distributed tracing/logging, and data consistency across multiple independent databases (handling distributed transactions via sagas or 2-phase commits).

### Problem 8: How do you identify a network bottleneck in a distributed system?
**Solution:** Use distributed tracing systems (like Zipkin or Jaeger) to inject a highly unique Trace ID at the ingress (API Gateway) and pass it along every microservice hop. You can then visualize exactly how many milliseconds the request spent traveling across the network versus processing inside a service.

### Problem 9: How does TLS/SSL encryption work in HTTPS?
**Solution:** It uses asymmetric encryption (public/private key) to negotiate a shared secret (symmetric key). The client gets the server's public key via a certificate. The client generates a random symmetric key, encrypts it with the server's public key, and sends it back. Only the server has the private key to decrypt it. Now both share a fast, symmetric key for the rest of the session.
