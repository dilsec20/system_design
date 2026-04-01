# Chapter 10: Databases and Message Queues

**Asked in:** VMware Inc, American Express

## 📊 Visual Flowchart

![Databases & Message Queues Flowchart](./images/databases_mq_flowchart.png)

## Databases and Message Queues: 3 Notes

### Note 1: SQL vs NoSQL Databases
- **SQL (Relational):** Data is stored in tables with strictly defined schemas (columns). Relationships between tables are built using Foreign Keys. Extremely powerful querying via SQL. Guarantees ACID properties (Atomicity, Consistency, Isolation, Durability). Examples: MySQL, PostgreSQL, Oracle.
- **NoSQL (Non-Relational):** Designed for flexibility and massive horizontal scale.
  - *Document Stores:* JSON-like structures (MongoDB). Good for unstructured data.
  - *Key-Value Stores:* Extremely fast lookups (Redis, DynamoDB).
  - *Column-Family:* Highly optimized for writing and analyzing massive datasets (Cassandra, HBase).
  - *Graph:* Optimized for complex relationships like social networks (Neo4j).

### Note 2: Message Queues (MQ)
A message queue is a form of asynchronous service-to-service communication used in serverless and microservices architectures. It temporarily stores messages until the receiving service processes them.
- **Why use them?** Decoupling. If Service A needs to tell Service B to perform a heavy task (like encoding a video), Service A drops a message in the queue and immediately tells the user "Processing started!" without waiting for Service B to actually finish.
- **Tools:** RabbitMQ, Amazon SQS.

### Note 3: Event Streaming Platforms (Kafka)
While traditional MQs (RabbitMQ) push a message to a consumer and immediately delete it, Event Streaming platforms (Apache Kafka or Amazon Kinesis) act more like a highly durable, append-only log.
- Messages are not deleted when read. This allows multiple completely different consumers to read the same stream of events at their own pace.

---

## Interview Problems: 4 Problems

### Problem 1: When should you explicitly choose a NoSQL database over an RDBMS (SQL)?
**Solution:**
1. You have a massive volume of unstructured or semi-structured data (like changing user configuration JSON blobs).
2. You require extreme write speeds that a single relational DB cannot handle (NoSQL databases are much easier to shard and scale horizontally).
3. Your application is "schema-less" and the data model changes constantly, making strict SQL migrations painful.
*(If you need heavily complex JOINs or guarantee absolute strict financial ACID transactions, you MUST stick with SQL).*

### Problem 2: Design an architecture where a Message Queue prevents a backend crash during a Black Friday sale.
**Solution:**
During Black Friday, users hit the "Purchase" button 10,000 times a second. If the API layer tries to execute 10,000 complex database transaction sequentially (checking inventory, charging credit cards), the DB will lock up and crash.
Instead, the API layer validates the request and immediately pushes an "Order Message" to RabbitMQ or Kafka. The API instantly returns `202 Accepted` to the user. A cluster of asynchronous Worker Nodes pulls messages from the queue at a controlled, safe rate (e.g., 500/sec) and processes the heavy database transactions steadily without crashing the DB.

### Problem 3: Explain the concepts of "Exactly-Once", "At-Most-Once", and "At-Least-Once" Delivery Guarantees.
**Solution:**
- **At-Most-Once:** Fire and forget. The message is sent. If it gets lost, it's gone. (Fastest, High Risk).
- **At-Least-Once:** The consumer must acknowledge (ACK) processing the message. If it fails, or the network drops the ACK, the queue re-delivers the message. (Very safe, but the consumer MUST be *idempotent*, meaning if it receives the same "Charge $10" message twice, it only charges the user *once*).
- **Exactly-Once:** Incredibly difficult to achieve in distributed systems. Usually involves complex transactional coordination between the Message Queue and the Database (Kafka supports this via transactional APIs).

### Problem 4: Describe the difference between a Push Model vs a Pull Model in message brokering.
**Solution:**
- **Push Model (RabbitMQ):** The broker immediately pushes events to the consumers as fast as possible. If the consumer is slow, it might get overwhelmed and crash. Often implemented with strict limits (prefetch count).
- **Pull Model (Kafka):** The consumer actively polls/fetches batches of events from the broker when it is ready. If there's a huge spike in traffic, the events just pile up safely on the disk in Kafka while the consumer chews through them at its own maximum speed without ever being overwhelmed.
