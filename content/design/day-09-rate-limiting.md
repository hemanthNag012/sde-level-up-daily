---
day: 9
title: "Rate limiting: token bucket, sliding window log"
summary: Protect a service from abuse and overload. The main algorithms, how to run one limit across many servers with Redis, and what to return when you say no.
---

## The problem this solves

One client in a retry loop, a scraper, or a traffic spike can exhaust a service for everyone. A **rate limiter** caps how much each caller can do per unit of time. It protects capacity, controls the cost of expensive operations and enforces plan quotas.

## Where it sits

```mermaid
flowchart LR
  C["Client"] --> GW["API gateway<br/>+ rate limiter"]
  GW -->|allowed| S["Service"]
  GW -->|over limit| X["429"]
  GW <--> R[("Redis<br/>counters")]
```

The key can be a user id, API key, IP, endpoint, or a combination. IP alone punishes people behind the same NAT.

## The algorithms

**Token bucket.** A bucket holds up to `capacity` tokens and refills at `rate` per second. Each request takes one. Bursts up to the capacity are allowed, and the long-run rate is bounded.

```cpp
struct TokenBucket {
    double capacity, ratePerSec, tokens, last;     // start with tokens == capacity
    bool allow(double now) {
        tokens = min(capacity, tokens + (now - last) * ratePerSec);   // refill lazily
        last = now;
        if (tokens < 1) return false;
        tokens -= 1;
        return true;
    }
};
```

No timer is needed: refill is computed when a request arrives.

**Leaky bucket.** Requests queue and drain at a constant rate. It smooths bursts, but adds delay.

**Fixed window counter.** Count requests per minute. Very cheap, but a caller can send the full limit at 0:59 and again at 1:00, so **2× the limit** passes in two seconds.

**Sliding window log.** Keep a timestamp per request, drop those older than the window, and count the rest. Exact, but memory grows with the limit.

**Sliding window counter.** Approximate the window from two fixed counters:

`estimate = current + previous × (fraction of the previous window still in view)`

| Algorithm | Memory per key | Bursts | Accuracy |
|---|---|---|---|
| Token bucket | 2 numbers | Allowed, bounded | Good |
| Leaky bucket | Queue | Smoothed | Constant output |
| Fixed window | 1 counter | Up to 2× at edges | Weak at boundaries |
| Sliding log | One entry per request | Not beyond limit | Exact |
| Sliding counter | 2 counters | Mostly smoothed | Close approximation |

## Distributed limiting

With many API servers, local counters let a caller get N times the limit. Keep state in a shared store and make **check-and-update atomic**.

A read then a write from the app is a race: two servers both see one token left. In Redis, do it in one **Lua script** (or a function), which runs atomically.

A sliding log maps naturally to a sorted set:

```
ZREMRANGEBYSCORE key 0 (now - window)
ZCARD key                      → if under the limit:
ZADD key now requestId
EXPIRE key window
```

## Failure and scale questions

| Question | Answer |
|---|---|
| Redis is down? | **Fail open** for ordinary APIs, **fail closed** for login or costly actions |
| Extra latency? | Local token buckets holding a share of the global limit, synced periodically |
| Hot key? | Shard the counter and sum, or pre-limit locally |
| Clock differences? | Use the store's clock |

## What to return

`429 Too Many Requests` with a `Retry-After` header, and optionally the remaining quota. Clients should back off with jitter (Day 8).

## Trade-offs

Precision costs memory and round trips. For most APIs a token bucket or sliding counter is enough; use a log only where the exact count matters, such as password attempts.

## How it shows up in system design

It appears in almost every design as a gateway concern, and as a full case study on Day 13. State the key, the limit, the algorithm, where state lives and what happens when that store fails.

## How to say it in the interview

> "I'd use a token bucket per API key at the gateway, because it allows short bursts while bounding the average. State lives in Redis and a Lua script refills and consumes atomically. Over the limit returns 429 with Retry-After. If Redis is unavailable I fail open for reads but closed for login."

## Further reading

- [How we built rate limiting capable of scaling to millions of domains](https://blog.cloudflare.com/counting-things-a-lot-of-different-things/): Cloudflare on the sliding window counter.
- [Scaling your API with rate limiters](https://stripe.com/blog/rate-limiters): Stripe's kinds of limiters and load shedding.
- [Redis: Lua scripting](https://redis.io/docs/latest/develop/programmability/eval-intro/): why scripts run atomically.
- [RFC 6585](https://www.rfc-editor.org/rfc/rfc6585): the definition of 429 Too Many Requests.
