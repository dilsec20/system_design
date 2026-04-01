# Chapter 12: Web Server

**Asked in:** Algo8, Amazon, +1

## 📊 Visual Flowchart

![Web Server Architecture Flowchart](./images/webserver_flowchart.png)

## Web Server: 2 Notes

### Note 1: What is a Web Server?
At its core, a Web Server is software that serves static or dynamic content to a client over the HTTP protocol. 
- **Static Content:** HTML, CSS, JavaScript, Images. (Servers like NGINX and Apache excel at this).
- **Dynamic Content:** The Web Server passes the request to an Application Server (e.g., Tomcat, Node.js, Django, Gunicorn) which runs code, queries a database, and generates HTML/JSON on the fly to return back through the Web Server to the client.

### Note 2: Web Server Architectures (Thread-Based vs Event-Driven)
How does a web server handle 10,000 users connecting at the exact same time?
- **Thread-Based (Apache HTTP Server/Tomcat):** For every new client connection, the server spawns a new OS thread (or takes one from a pre-allocated Thread Pool) to handle that request. 
  - *Problem:* Threads consume RAM (typically 1MB-2MB per thread). 10,000 connections = 10GB of RAM just for the threads, plus massive CPU context-switching overhead. Limits scalability (The C10K Problem).
- **Event-Driven / Asynchronous (NGINX / Node.js):** Uses a single (or very few) threads running an Event Loop. When a request comes in and needs to wait for the database (I/O), the thread doesn't block. It parks that request in a callback queue and immediately handles the next user's connection. 
  - *Benefit:* Can handle hundreds of thousands of concurrent connections with minimal RAM usage.

---

## Interview Problems: 3 Problems

### Problem 1: What is the "C10K Problem"? How did modern web servers solve it?
**Solution:**
The C10K problem was the challenge of configuring web servers to handle 10,000 concurrent client connections. 
Legacy servers (like early versions of Apache) used a thread-per-connection model. Spawning 10,000 threads exhausted the server's RAM and caused the CPU to spend all its time context-switching between threads rather than actually processing data.
Modern servers like NGINX solved it by replacing the thread-per-connection model with an asynchronous, event-driven architecture using Kernel-level event notification mechanisms (`epoll` in Linux, `kqueue` in FreeBSD). A single NGINX worker thread can easily manage tens of thousands of idle or active connections efficiently.

### Problem 2: Describe the role of a Web Server vs an Application Server in a standard 3-Tier Architecture.
**Solution:**
1. **Tier 1 (Presentation/Web Server):** Usually NGINX or Apache. It handles the raw HTTP connection, terminates SSL/TLS (decryption), serves static files (images, CSS) directly from disk, and acts as a reverse proxy, forwarding complex dynamic requests to the App Server.
2. **Tier 2 (Application Server/Logic):** Spring Boot, Node.js, Django. It receives the forwarded request, executes business logic, and interacts with the database.
3. **Tier 3 (Data/Database):** MySQL, MongoDB. Stores the long-term state.
*Separating Web and App servers provides better security (App server isn't exposed to the internet), easier scaling, and separation of concerns.*

### Problem 3: If you have a highly CPU-intensive application (e.g., video rendering, heavy math calculations), is Node.js a good choice for your application server?
**Solution:**
No, absolutely not. Node.js uses a single-threaded Event Loop. 
It is fantastic for I/O-bound tasks (waiting for databases, waiting for network requests) because the event loop never blocks. However, if you give Node.js a CPU-bound task (like calculating primes or rendering video), that single thread is locked. It cannot run the event loop, meaning *every single other user connecting to the server will freeze* and time out until that one math calculation finishes.
For CPU-bound tasks, you need multi-threaded languages like Java, C++, or Go, or you must offload the heavy work from Node.js to a background Worker Queue.
