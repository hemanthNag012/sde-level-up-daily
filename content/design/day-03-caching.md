---
day: 3
title: "Caching: cache-aside, write-through, eviction, Redis"
summary: Where to cache, how reads and writes keep the cache and DB in sync, what to evict, and the failure modes (stampede, hot keys, staleness). Plus cache compression as a cost example.
---

## The problem caching solves

Databases are slow compared with memory (milliseconds vs ~100 nanoseconds), and they're expensive to scale. Most workloads are **read-heavy and skewed**: a small fraction of keys gets most of the traffic. A cache keeps those hot results in memory, which:

- cuts latency (p99 from tens of ms to ~1 ms),
- cuts database load (often 80–95% of reads never reach it),
- cuts cost.

The price is **a second copy of the data that can be wrong**. Every caching decision is a trade-off between freshness, speed and complexity.

## Where caches live

```mermaid
flowchart TD
  B["Browser cache"] --> CDN["CDN edge"] --> GW["API gateway"] --> APP["App in-process cache"] --> R[("Redis / Memcached")] --> DB[("Database")]
```

| Layer | Caches | Notes |
|---|---|---|
| Browser | Static files, API responses with Cache-Control | Free, but you can't purge it |
| CDN | Images, JS, public pages | Huge offload, global latency |
| In-process | Config, small lookups | Fastest, but each server has its own copy |
| Distributed (Redis) | Sessions, query results, computed objects | Shared by all servers |

## Read and write strategies

**Cache-aside (lazy loading)**, the default:

```mermaid
sequenceDiagram
  participant App
  participant Cache
  participant DB
  App->>Cache: GET key
  alt hit
    Cache-->>App: value
  else miss
    App->>DB: query
    DB-->>App: value
    App->>Cache: SET key value TTL
  end
```

- Only requested data gets cached, and the cache can fail without the app breaking.
- First request after a miss is slow, and data can be stale until the TTL expires or you invalidate.
- **On writes:** update the DB, then **delete** the cache key (don't overwrite it). Deleting avoids a race where two writers leave an old value in the cache.

**Write-through:** the app writes to the cache, and the cache layer synchronously writes to the DB.
- The cache is always fresh for written keys.
- Writes are slower, and you cache data that may never be read.

**Write-behind (write-back):** write to the cache, flush to the DB asynchronously in batches.
- Very fast writes.
- **Risk of data loss** if the cache dies before flushing. Rarely acceptable for financial or health data.

**Read-through:** like cache-aside, but the cache library loads from the DB on a miss. Cleaner code, same semantics.

| Strategy | Read latency | Write latency | Freshness | Data-loss risk |
|---|---|---|---|---|
| Cache-aside | Miss = slow | Normal | TTL or invalidation | None |
| Write-through | Fast | Slower | Fresh | None |
| Write-behind | Fast | Fastest | Fresh in cache | **Yes** |

## Eviction: what to drop when memory is full

| Policy | Evicts | Good for |
|---|---|---|
| LRU | Least recently used | General purpose (you'll build one on Day 8) |
| LFU | Least frequently used | Stable popularity, e.g. product catalogs |
| TTL | Anything past its expiry | Data with a natural freshness window |
| Random | Any key | Surprisingly decent, very cheap |

Redis supports these through `maxmemory-policy`, e.g. `allkeys-lru`, `volatile-ttl`, `allkeys-lfu`.

## Failure modes interviewers ask about

| Problem | What happens | Fix |
|---|---|---|
| **Cache stampede** | A hot key expires and 10K requests hit the DB at once | Lock or single-flight per key, early probabilistic refresh, serve stale while refreshing |
| **Hot key** | One key overloads one cache node | Replicate the key, add a local in-process cache, split the key |
| **Cache penetration** | Requests for keys that don't exist always miss | Cache "not found" briefly, or a Bloom filter |
| **Avalanche** | Many keys expire together | Add random jitter to TTLs |
| **Stale data** | A write isn't reflected | Delete-on-write, short TTLs, change-data-capture invalidation |
| **Cache down** | All traffic hits the DB | Circuit breaker, rate limit, keep DB sized for degraded mode |

## Redis in one minute

- In-memory data-structure server: strings, hashes, lists, sets, sorted sets, streams.
- Single-threaded command execution, so individual commands are atomic. Use `MULTI` or Lua for multi-step atomicity.
- Persistence: RDB snapshots and/or AOF log (still a cache first, not your system of record).
- Scale: replicas for reads and failover (Sentinel), **Redis Cluster** shards keys across 16,384 hash slots.
- Beyond caching: rate limiters (Day 9), leaderboards with sorted sets, distributed locks (carefully), pub/sub.

## Example: cache compression

Caches cost money, because memory is expensive. When large values fill it up, one way to cut the cost is to compress them.

- **How it works:** compress the value before `SET` and decompress it after `GET`.
- **Codec choice:** fast codecs (LZ4, Snappy) add little latency. Stronger ones (gzip, Zstandard) save more memory but use more CPU.
- **What to compress:** large, repetitive payloads such as JSON. Small values can get bigger, so set a minimum size.
- **Safe rollout:** mark the format in the value or key, and read both formats until the old entries expire.
- **What to measure:** memory used, hit rate, p99 latency and app CPU, before and after.

## How to say it in the interview

> "Reads dominate, so I'll put Redis in front of the database with cache-aside: on a miss, read from the DB and populate with a TTL, and on writes, update the DB and delete the key. I'll add jittered TTLs against avalanches and single-flight refresh on hot keys against stampedes. If Redis goes down, the app falls back to the DB behind a circuit breaker."

## Further reading

- [Caching Best Practices](https://aws.amazon.com/caching/best-practices/): AWS: lazy loading vs write-through, TTLs, thundering herds.
- [Key eviction](https://redis.io/docs/latest/develop/reference/eviction/): Redis docs: every maxmemory-policy and how its approximate LRU/LFU works.
- [Cache](https://github.com/donnemartin/system-design-primer#cache): System Design Primer: caching layers and update strategies.
- [Latency Numbers Every Programmer Should Know](https://gist.github.com/jboner/2841832): Why memory beats disk and network by orders of magnitude.
