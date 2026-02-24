# Design Notification System

**Frequently Asked at:** Amazon, Apple, Google, Meta, Uber

---

## 1. Requirements Clarification

### Functional
- Send notifications to millions of users via multiple channels:
  - **Push Notifications** (iOS APNS, Android FCM)
  - **SMS** (Twilio)
  - **Email** (SendGrid, Amazon SES)
- Support real-time, scheduled, and event-triggered notifications.
- Users can opt-in/out of specific notification types.
- Rate limiting to prevent spam.
- Analytics: Track delivery rates, open rates, click-through rates.

### Non-Functional
- **Soft Real-time:** Deliver within a few seconds.
- **High Throughput:** Send 10M+ notifications per day.
- **Reliability:** A notification must not be lost (at-least-once delivery).
- **No Duplicates:** Idempotent delivery to prevent sending the same notification twice.

---

## 2. High-Level Architecture

```
[Triggering Services]
   │ (e.g., OrderService fires "Your order shipped!")
   ▼
[Notification Service (API)]
   │
   ├──1. Validate request (user exists, not opted-out)
   ├──2. Fetch user preferences from [User Preferences DB]
   ├──3. Fetch device tokens from [Device Info DB]
   │
   ▼
[Message Queue (Kafka)]
   │
   ├──► [Push Notification Worker Pool] ──► [APNS (Apple)] / [FCM (Google)]
   ├──► [SMS Worker Pool]              ──► [Twilio API]
   └──► [Email Worker Pool]            ──► [SendGrid / Amazon SES]
         │
         ▼
   [Notification Log DB (Cassandra)]
   (For analytics: notification_id, user_id, channel, status, timestamp)
```

---

## 3. Critical Design Decisions

### Why a Message Queue is Non-Negotiable
If the Notification Service directly calls APNS/FCM/Twilio synchronously:
- A slow response from Apple's APNS blocks the entire service.
- If APNS is down for 5 minutes, all push notifications are lost forever.

By using Kafka/RabbitMQ:
- The Notification Service instantly pushes the message to the queue and returns `202 Accepted`.
- Dedicated Worker pools consume from the queue at their own pace.
- If APNS is down, the messages safely sit in Kafka and are retried automatically.

### Preventing Duplicate Notifications
If a Worker picks a message from Kafka, sends the push notification, and then crashes BEFORE acknowledging the message, Kafka will re-deliver it to another Worker, causing a duplicate push.

**Solution: Idempotency Key.**
Before sending, the Worker checks a Redis Set: `SISMEMBER sent_notifications <notification_id>`.
- If **not present** → Send notification, then `SADD sent_notifications <notification_id>` with a 24hr TTL.
- If **present** → Skip it. Already sent.

### Rate Limiting
Users should not be bombarded. Implement a per-user rate limiter:
- Rule: "Max 5 push notifications per hour per user."
- Use a Redis counter: `INCR user:123:push_count` with a 1-hour TTL.
- If count exceeds 5, drop the notification or defer it.

### User Preferences & Opt-Out
```json
// User Preferences Document (MongoDB / DynamoDB)
{
  "user_id": 12345,
  "push_enabled": true,
  "sms_enabled": false,
  "email_enabled": true,
  "quiet_hours": { "start": "22:00", "end": "08:00" },
  "opted_out_topics": ["marketing", "recommendations"]
}
```

---

## 4. Retry Strategy with Exponential Backoff

When a notification delivery fails (e.g., APNS returns 503):

```
Attempt 1: Wait 1 second → Retry
Attempt 2: Wait 2 seconds → Retry
Attempt 3: Wait 4 seconds → Retry
Attempt 4: Wait 8 seconds → Retry
Attempt 5: Wait 16 seconds → Retry
...
After 5 failures → Move message to DEAD LETTER QUEUE (DLQ)
```

A Dead Letter Queue stores permanently failed messages for manual investigation (e.g., the user's device token was revoked by Apple).

---

## 5. Analytics Pipeline

```
[Workers] ──► Push delivery event to [Kafka Analytics Topic]
                     │
                     ▼
           [Apache Flink / Spark Streaming]
                     │
                     ▼
           [Data Warehouse (Redshift / BigQuery)]
                     │
                     ▼
           [Dashboard (Grafana)]
           Shows: Delivery Rate, Open Rate, Click-Through Rate per campaign
```

---

## 6. Key Interview Talking Points

1. **Always start with the Message Queue** — This is the architectural backbone. Without it, the system is fragile.
2. **Mention Idempotency** — This is what separates a senior-level answer from a junior one.
3. **Discuss the Dead Letter Queue** — Shows you think about failure modes.
4. **Third-Party Limitations:** APNS has strict rate limits (~4000 connections/server). You need a connection pool manager.
5. **Priority Queues:** Not all notifications are equal. "Your password was reset" (critical, send NOW) vs "Weekly digest" (low priority, can wait). Use separate Kafka topics with different consumer priorities.
