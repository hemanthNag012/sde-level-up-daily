---
day: 7
title: "Framework redo: design Pastebin"
summary: The Day 1 five-step framework applied end to end to a paste-sharing service, with estimates, API, storage split, expiry and the deep dives worth choosing.
---

## The problem this solves

A framework is only useful once you can run it without looking. Pastebin is a good test: it looks like the URL shortener, but the stored **content is large**, which changes the storage choice.

**Before reading on:** set a 35-minute timer, run the five steps on paper, then compare.

## 1. Requirements

**Functional**
- Create a paste (text) and get a short link.
- Read a paste by its link.
- Optional expiry: 10 minutes, 1 day, never.
- Public or unlisted. Accounts, editing and search are out of scope.

**Non-functional**
- Read-heavy, low-latency reads, highly available.
- A saved paste must not be lost (durability).
- Links should be hard to guess.
- Seconds of delay before a new paste is cached everywhere is fine.

## 2. Estimates

Assume 1M new pastes a day, 10 reads per write, average size 10 KB, maximum 1 MB.

| Quantity | Calculation | Result |
|---|---|---|
| Writes | 1M / 10⁵ s | ~10/s, peak ~30/s |
| Reads | 10 × writes | ~100/s, peak ~300/s |
| Read bandwidth at peak | 300 × 10 KB | ~3 MB/s |
| Storage per day | 1M × 10 KB | 10 GB |
| Storage over 5 years | 10 GB × 365 × 5 | ~18 TB |
| Metadata over 5 years | ~1.8B rows × 200 B | ~360 GB |

Say the conclusion out loud: *request rates are small; the interesting part is cheap, durable storage for terabytes of text.*

## 3. API and data model

```
POST /pastes        { content, expiresIn?, visibility }  → 201 { id, url }
GET  /pastes/{id}                                        → 200 { content, createdAt } | 404
DELETE /pastes/{id}  (owner token)                       → 204
```

```
Paste(id PK, blobKey, size, visibility, createdAt, expiresAt, deleteTokenHash)
```

Lookup is by `id` only, so a key-value store or a single relational table both work.

## 4. High-level design

```mermaid
flowchart TD
  C["Client"] --> CDN["CDN"]
  CDN --> LB["Load balancer"]
  LB --> API["Stateless API servers"]
  API --> Cache[("Cache:<br/>hot pastes")]
  API --> Meta[("Metadata DB")]
  API --> Blob[("Object storage:<br/>paste content")]
  Cron["Expiry sweeper"] --> Meta
  Cron --> Blob
```

**Write path:** validate size → generate an id → put the content in object storage → insert the metadata row → return the link. Writing the blob first means a failure leaves an orphan blob (harmless, swept later), not a link that points at nothing.

**Read path:** CDN → cache → metadata (check expiry) → object storage → fill the cache.

## 5. Deep dives

**Why split metadata and content?** Large values make database rows heavy, backups slow and storage expensive. Object storage is cheap and very durable. Very small pastes could be stored inline to save a round trip.

**Generating ids**

| Option | Pros | Cons |
|---|---|---|
| Random base62, 8+ characters | Unguessable, no coordination | Must handle the rare collision with a conditional insert |
| Counter + base62 | Never collides | Guessable, needs range allocation |
| Hash of content | De-duplicates | Same text shares a link and its expiry |

Pick random ids: unlisted pastes rely on not being guessable.

**Expiry:** check `expiresAt` on every read (correctness), and delete in the background (cost). Never let a CDN or cache TTL run past the expiry time.

**Abuse and safety:** rate limit creation per user and IP, cap the size, serve content as `text/plain` with `X-Content-Type-Options: nosniff` so a paste can't run as HTML, and offer a report-and-remove path.

## Trade-offs

| Decision | Chosen | Given up |
|---|---|---|
| Content in object storage | Cost and durability | One extra hop on a miss |
| CDN for public pastes | Latency and offload | Deletes need a cache purge |
| Lazy expiry + sweeper | Simple, correct | Dead data lingers briefly |

## How to say it in the interview

> "Traffic is modest, but we store around 18 TB of text over five years, so I keep small metadata rows in a database and the content in object storage. Ids are random base62 so unlisted links can't be enumerated. Reads go through a CDN and cache, expiry is enforced on read and cleaned up by a sweeper, and creation is rate limited."

## Self-score

- Did you ask about size limits and expiry before drawing?
- Did a number justify the object storage choice?
- Did you walk one read and one write end to end?
- Did you say what happens when a write half fails?

## Further reading

- [Design Pastebin.com](https://github.com/donnemartin/system-design-primer/blob/master/solutions/system_design/pastebin/README.md): System Design Primer's worked solution, worth comparing with yours.
- [Data protection in Amazon S3](https://docs.aws.amazon.com/AmazonS3/latest/userguide/DataDurability.html): why object storage suits data you must not lose.
- [System Design Delivery Framework](https://www.hellointerview.com/learn/system-design/in-a-hurry/delivery): the time budget to hold yourself to.
