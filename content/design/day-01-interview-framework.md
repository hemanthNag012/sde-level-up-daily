---
day: 1
title: The system design interview framework
summary: A repeatable 45-minute structure (requirements, estimates, API, high-level design, deep dive) so you never freeze on the opening question.
---

## Why a framework at all

System design rounds are **open-ended on purpose**. The interviewer isn't checking whether you land on "the right architecture". They're watching *how you think*: do you clarify before building, quantify before choosing, and reason about trade-offs instead of naming technologies?

A fixed structure solves the biggest failure mode at SDE 2 level, which is **jumping straight to boxes and arrows**. It also gives you checkpoints to sync with the interviewer, so you spend the time on what *they* care about.

## The five steps and a time budget (45 min)

```mermaid
flowchart TD
  R["1. Requirements<br/>5-7 min"] --> E["2. Estimates<br/>3-5 min"] --> A["3. API + data model<br/>5 min"] --> H["4. High-level design<br/>10-12 min"] --> D["5. Deep dive<br/>15 min"]
```

Keep ~3 minutes at the end for bottlenecks, failure modes and "what I'd do next".

## 1. Requirements: what are we building?

Split them into two lists and **write both on the board**.

**Functional:** what the user can do. Pin down 3–4 core features and explicitly park the rest.
> "For a URL shortener: create a short link, redirect, optional custom alias, optional expiry. Analytics I'll treat as out of scope unless you want it."

**Non-functional:** the qualities that drive the architecture. Ask about:

| Quality | Question to ask | Why it changes the design |
|---|---|---|
| Scale | How many users / requests per day? | Single box vs sharded fleet |
| Read/write ratio | Mostly reads? | Caching and replicas pay off |
| Latency | What's acceptable p99? | Caching, CDN, precomputation |
| Consistency | Can users see stale data briefly? | Strong vs eventual, which DB |
| Availability | Is downtime acceptable? | Redundancy, multi-AZ, failover |
| Durability | Can we ever lose data? | Replication, backups, WAL |

**Tip:** in healthcare and fintech, privacy (PII/PHI), auditability and correctness usually outrank latency. Ask about them, because it signals domain awareness.

## 2. Back-of-the-envelope estimates

You need **orders of magnitude**, not precision. The point is to justify choices later ("~10K reads/s fits on a cache cluster, so we don't need X").

Numbers worth memorizing:

| Quantity | Value |
|---|---|
| Seconds per day | ~86,400 ≈ **10⁵** |
| 1M requests/day | ≈ **12 req/s** average |
| Peak traffic | ≈ **2–3×** average |
| Read from memory | ~100 ns |
| Read 1 MB sequentially from SSD | ~1 ms |
| Round trip within a data center | ~0.5 ms |
| Round trip across continents | ~150 ms |

Worked example: 100M new URLs/month, reads 100× writes.
- Writes: 100M / (30 × 10⁵ s) ≈ **40/s**, peak ~100/s.
- Reads: **4,000/s**, peak ~10K/s.
- Storage: 100M × 12 months × 5 years × ~500 bytes ≈ **3 TB** over 5 years.

Conclusion you can say out loud: *read-heavy, small records, a few TB. Caching matters more than write throughput.*

## 3. API and data model

Define the contract **before** the architecture. It forces clarity about what the system actually does.

```
POST /urls            { longUrl, alias?, expiresAt? }  → 201 { shortCode }
GET  /{shortCode}                                       → 301/302 Location: longUrl
```

Then the core entities and their access patterns:

```
Url(shortCode PK, longUrl, ownerId, createdAt, expiresAt)
```

Access patterns decide the database. "Lookup by shortCode" is a pure key-value access, so almost any store works and a KV store fits best.

## 4. High-level design

Draw the simplest design that meets the functional requirements, then evolve it for the non-functional ones.

```mermaid
flowchart LR
  C["Client"] --> LB["Load balancer"]
  LB --> S1["App server"]
  LB --> S2["App server"]
  S1 --> Cache[("Cache")]
  S2 --> Cache
  S1 --> DB[("Database")]
  S2 --> DB
```

Walk **one request end to end** ("a redirect hits the LB, goes to a stateless app server, checks the cache, falls back to the DB, returns a 302"). It proves the design works before you optimize.

## 5. Deep dive

Pick **2–3 hard parts** and go deep. Let the interviewer steer ("Which part would you like me to go deeper on?"). Typical choices:

- **The hardest correctness problem:** unique ID generation, double-booking, exactly-once payments.
- **The scaling bottleneck:** hot keys, the write path, fan-out.
- **Failure handling:** what if the cache dies, a region goes down, a message is delivered twice?

For each one, use the pattern **options → trade-offs → choice → why**:
> "For short codes I could hash the URL, use a counter with base62, or pre-generate keys. Hashing risks collisions, and a single counter is a bottleneck and a single point of failure. I'll use counter ranges handed out to each server, so there's no coordination per request."

## Signals interviewers score at SDE 2

| They look for | What it sounds like |
|---|---|
| Clarifying scope | "Before designing, let me confirm the core use cases…" |
| Quantitative reasoning | "~10K reads/s at peak, so one DB won't cut it without a cache" |
| Trade-off thinking | "This gives us X at the cost of Y. Given our requirement Z, that's acceptable" |
| Depth in one area | A crisp, correct deep dive beats a shallow tour of 12 boxes |
| Ownership of failures | "If this node dies, here's what happens…" |

## Common mistakes

- Designing before asking a single question.
- Name-dropping (Kafka! Cassandra! Kubernetes!) without saying *why*.
- Spending 20 minutes on requirements and never reaching the deep dive.
- Ignoring the interviewer's hints. When they ask about something, that's the deep dive they want.

## Practice for today

Run the framework on **"design a URL shortener"** for 20 minutes on paper, just steps 1–4. You'll do the full version on Day 10 (case study) and redo it on Day 14.

## Further reading

- [System Design Delivery Framework](https://www.hellointerview.com/learn/system-design/in-a-hurry/delivery): Hello Interview's step-by-step version of this structure, with time budgets.
- [Back-of-the-envelope calculations](https://github.com/donnemartin/system-design-primer#back-of-the-envelope-calculations): System Design Primer: estimation tables and powers of two.
- [Latency Numbers Every Programmer Should Know](https://gist.github.com/jboner/2841832): The classic latency table behind the estimates above.
- [Designing Data-Intensive Applications](https://dataintensive.net/): Martin Kleppmann's book: the best single deep reference for the whole design track.
