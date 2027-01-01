---
day: 8
title: "Queues and async: Kafka, SQS, retries, DLQ"
summary: Why work moves off the request path, how a log differs from a queue, and how to make retries safe with idempotency, backoff and dead-letter queues.
---

## The problem this solves

Some work is slow, spiky or unreliable: sending a batch of emails, generating reports, calling a third-party API. Doing it inside the request makes users wait and ties your availability to the slowest dependency.

A **queue** lets the API accept the job, answer immediately, and let workers process it at their own pace.

```mermaid
flowchart LR
  C["Client"] --> API["API"]
  API -->|"202 + job id"| C
  API --> Q[("Queue")]
  Q --> W1["Worker"]
  Q --> W2["Worker"]
  W1 --> D["Email provider"]
  W2 --> D
  Q -.->|"failed too often"| DLQ[("Dead-letter queue")]
```

You get buffering of spikes, independent scaling of producers and consumers, and isolation from failures.

## Queue vs log

| | Queue (SQS, RabbitMQ) | Log (Kafka) |
|---|---|---|
| Model | A message is removed once processed | Records are kept; consumers track an offset |
| Consumers | Compete for messages | Each consumer group reads the whole stream |
| Ordering | Not guaranteed (SQS standard), per group (FIFO) | Per partition |
| Replay | No | Yes, within retention |
| Parallelism | Add workers | Up to one consumer per partition in a group |
| Best for | Task distribution | Event streams, many subscribers, replay |

Kafka 4.2 also made **share groups** generally available, which give queue-style, per-record acknowledgement on top of a topic.

**SQS essentials:** a received message is hidden for the **visibility timeout**. Delete it when done, or it reappears. Payloads are limited to 1 MiB, so put large data in object storage and send a reference.

**Kafka essentials:** the record key picks the partition, so use `orderId` or `userId` when order matters. `acks=all` with replication protects against losing a broker.

## Delivery guarantees

| Guarantee | Behaviour | Risk |
|---|---|---|
| At most once | Acknowledge, then process | Lost work |
| At least once | Process, then acknowledge | Duplicates |
| Exactly once | Needs cooperation from the consumer's side effects | Complex, limited scope |

In practice: **at least once + an idempotent consumer**. A worker can crash after sending the email and before acknowledging.

```mermaid
sequenceDiagram
  participant Q as Queue
  participant W as Worker
  participant DB
  participant P as Provider
  Q->>W: job 42
  W->>DB: claim job 42 (unique key)
  alt already done
    W->>Q: ack
  else new or unfinished
    W->>P: send, idempotency key 42
    W->>DB: mark done
    W->>Q: ack
  end
```

## Retries and dead-letter queues

- **Retry only what can succeed later:** timeouts, 429, 503. A validation error will fail forever.
- **Exponential backoff with jitter**, for example 1 s, 2 s, 4 s with randomness, so failures don't retry in lockstep.
- **Cap the attempts**, then move the message to a **DLQ**.
- **A DLQ needs an owner:** alert on depth, record why each message failed, and have a tool to replay after the fix.
- **Poison messages** crash every worker that reads them. The attempt cap is what stops them.

## The dual-write problem

Saving a row and publishing an event are two separate systems, and one can fail. The **transactional outbox** writes the event into a table in the same transaction, and a relay publishes it afterwards.

## Trade-offs

| Choice | Gain | Cost |
|---|---|---|
| Async processing | Fast responses, resilience | Eventual results, status tracking needed |
| Batching | Throughput, lower cost | Added latency, partial failures |
| Strict ordering | Correct sequences | Less parallelism, one bad message blocks its partition |

## How it shows up in system design

Notifications, media processing, order pipelines, feed fan-out, audit trails. Watch **queue depth** and **age of the oldest message**: they tell you when consumers are falling behind. Have a plan for **backpressure**: add workers, slow producers, or drop low-priority work.

## How to say it in the interview

> "Sending is slow and the provider rate limits, so the API writes a job and returns 202. Workers consume at a controlled rate. Delivery is at least once, so each job has an idempotency key. Transient errors retry with exponential backoff and jitter, and after five attempts the job goes to a dead-letter queue that alerts us."

## Further reading

- [Timeouts, retries, and backoff with jitter](https://aws.amazon.com/builders-library/timeouts-retries-and-backoff-with-jitter/): Amazon Builders' Library on retrying safely.
- [Amazon SQS visibility timeout](https://docs.aws.amazon.com/AWSSimpleQueueService/latest/SQSDeveloperGuide/sqs-visibility-timeout.html): how redelivery works.
- [Apache Kafka documentation](https://kafka.apache.org/documentation/): partitions, consumer groups and delivery semantics.
- [Transactional outbox](https://microservices.io/patterns/data/transactional-outbox.html): the fix for the dual-write problem.
