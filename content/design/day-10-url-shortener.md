---
day: 10
title: "Case study: URL shortener"
summary: The classic read-heavy design in full. Estimates, short-code generation, storage, redirects and caching, analytics, and who is allowed to do what.
---

## The problem this solves

Turn a long URL into a short one that redirects fast and reliably. It is small enough to finish in 35 minutes and has real depth in **id generation, caching and failure handling**. Day 1 asked you for steps 1–4; this is the full version.

## Requirements and estimates

**Functional:** create a short link (optional alias and expiry), redirect, delete your own link, count clicks.
**Non-functional:** redirects under ~50 ms at p99, highly available, links never lost, codes not trivially enumerable.

| Quantity | Value |
|---|---|
| New links | 100M a month ≈ 40/s |
| Redirects (100:1) | ≈ 4,000/s, peak ~10,000/s |
| Rows after 5 years | 6B |
| Storage at ~500 B each | ≈ 3 TB |
| Base62, 7 characters | 62⁷ ≈ 3.5 × 10¹² codes, plenty |

## API and data model

```
POST   /urls          { longUrl, alias?, expiresAt? }  → 201 { shortCode }
GET    /{shortCode}                                    → 302 Location: longUrl
DELETE /urls/{code}   (owner only)                     → 204
GET    /urls/{code}/stats                              → { clicks }
```

```
Url(shortCode PK, longUrl, ownerId, createdAt, expiresAt)
```

## High-level design

```mermaid
flowchart TD
  C["Client"] --> LB["Load balancer"]
  LB --> R["Redirect service"]
  LB --> W["Create / manage service"]
  R --> Cache[("Cache")]
  Cache -.miss.-> DB[("Key-value store,<br/>partitioned by code")]
  W --> DB
  W --> Ids["Id range allocator"]
  R --> Q[("Click events queue")]
  Q --> A["Aggregator"] --> S[("Analytics store")]
```

Reads and writes are separate services, so a burst of creations can't slow redirects.

## Deep dive 1: generating the code

| Approach | Good | Bad |
|---|---|---|
| Hash the URL, take 7 characters | Stateless, de-duplicates | Collisions need check and retry; owners share a code |
| Random code | Unguessable | Must insert conditionally and retry |
| Global counter, base62 | No collisions | Single point of failure, guessable |
| **Counter ranges per server** | No per-request coordination | Gaps when a server dies (harmless) |

Use ranges: each server leases, say, 10,000 ids. To stop enumeration, pass the id through a reversible scramble (a keyed permutation) before base62. Custom aliases go through a conditional insert.

## Deep dive 2: the redirect path

```mermaid
sequenceDiagram
  participant B as Browser
  participant S as Redirect service
  participant C as Cache
  participant D as DB
  B->>S: GET /abc1234
  S->>C: get
  alt miss
    S->>D: get by key
    S->>C: set with TTL
  end
  S-->>B: 302 to the long URL
  S--)S: publish click event (async)
```

- **301 vs 302:** 301 is cached by browsers, so it saves load but hides clicks and makes deletion hard to enforce. **302** keeps control.
- Cache "not found" briefly, so random codes don't hammer the database.
- Never let the cache TTL outlive the link's expiry. On delete, remove the cache key.

## Deep dive 3: access and abuse

- Redirects are public. **Create, delete and stats require authentication**, and the service checks ownership on every call, not only at login.
- Rate limit creation (Day 9) and check destinations against malware and phishing lists.
- Only accept `http` and `https` targets, which blocks `javascript:` links.

## Failure modes

| Failure | Effect and answer |
|---|---|
| Cache node down | More database reads; replicas and capacity headroom |
| Id allocator down | Servers keep using their leased range |
| Analytics pipeline down | Redirects continue; events wait in the queue |
| Region down | Replicated store, route to another region |

## Trade-offs

Availability of redirects matters more than instant consistency: a new link taking a second to appear everywhere is acceptable, but a redirect that fails is not. Click counts are eventually consistent by design.

## How to say it in the interview

> "It's a read-heavy key-value problem, about 100 reads per write. Codes are base62 of ids leased in ranges, scrambled so they can't be walked. Redirects go cache first, then a partitioned key-value store, and return 302 so I can count and revoke. Clicks are published asynchronously so analytics never slows a redirect."

## Further reading

- [Design a URL shortener](https://www.hellointerview.com/learn/system-design/problem-breakdowns/bitly): Hello Interview's breakdown.
- [Design Pastebin / Bit.ly](https://github.com/donnemartin/system-design-primer/blob/master/solutions/system_design/pastebin/README.md): System Design Primer's worked solution.
- [Announcing Snowflake](https://blog.x.com/engineering/en_us/a/2010/announcing-snowflake): another way to make unique ids without coordination.
- [MDN: Redirections in HTTP](https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/Redirections): what 301, 302, 307 and 308 mean.
