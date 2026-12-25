---
day: 5
title: Replication, sharding and consistent hashing
summary: Replication copies data for availability and read scale; sharding splits it for write scale and size. Consistent hashing lets you add nodes without reshuffling everything.
---

## Two different problems

| | Replication | Sharding (partitioning) |
|---|---|---|
| What | **Copies** of the same data on several nodes | **Splits** the data so each node holds a part |
| Solves | Availability, durability, read throughput | Write throughput, data that doesn't fit one node |
| Doesn't solve | Write throughput (every copy takes every write) | Availability (need replication too) |

Real systems use **both**: data is sharded, and each shard is replicated.

## Replication

### Leader–follower (primary–replica)

```mermaid
flowchart LR
  C["writes"] --> P[("Leader")]
  P -- "replication log" --> F1[("Follower")]
  P -- "replication log" --> F2[("Follower")]
  R["reads"] --> F1
  R --> F2
```

- All writes go to the leader. Followers apply its log and serve reads.
- **Synchronous** replication: the leader waits for followers to confirm. No data loss on failover, but writes are slower, and a slow follower stalls writes.
- **Asynchronous:** the leader confirms immediately. Fast, but **replication lag**: a follower may be behind, and a failover can lose the latest writes.
- Common middle ground: **semi-sync**, where one follower is synchronous and the rest are async.

**Replication lag problems and fixes:**

| Problem | Example | Fix |
|---|---|---|
| Read-your-writes | You update your profile, refresh, and see the old one | Route a user's reads to the leader for a short time after they write |
| Monotonic reads | Refreshing shows newer data, then older data | Pin each user to one replica |
| Failover data loss | Async follower promoted without the last writes | Semi-sync, or accept it explicitly |

**Failover:** detect that the leader is dead (heartbeat timeout), promote the most up-to-date follower, and redirect clients. Watch for **split brain**, where two nodes both think they're the leader. Fencing tokens or a consensus system (Raft, ZooKeeper, etcd) prevent it.

### Multi-leader and leaderless

- **Multi-leader:** a leader per region, so writes are local. Concurrent writes to the same row **conflict**, and you need last-write-wins, merging or CRDTs (Day 30).
- **Leaderless (Dynamo, Cassandra):** write to N replicas and consider it successful when W confirm; read from R. With **W + R > N**, the read and write sets overlap, so a read sees the latest write. You'll go deeper on quorums on Day 6.

## Sharding

Split the data by a **shard key** so each shard handles a fraction of reads, writes and storage.

| Strategy | How | Pros | Cons |
|---|---|---|---|
| **Range** | `A–F → shard 1, G–M → shard 2` | Range queries stay on one shard | **Hot spots** (e.g. sharding by date: today's shard gets all writes) |
| **Hash** | `hash(key) mod N` | Even distribution | Range queries hit every shard; **changing N moves almost every key** |
| **Directory / lookup** | A service maps key → shard | Full flexibility | The directory becomes critical infrastructure |
| **Geo** | By region or tenant | Data residency, locality | Uneven region sizes |

**Choosing a shard key is the important decision:**
- High cardinality and even distribution.
- Matches the dominant access pattern, so common queries hit **one** shard. For example, shard a chat app by `conversation_id`, so a conversation's messages live together.
- Avoid monotonically increasing keys (timestamps, auto-increment IDs) with range sharding.

**What sharding costs you:**
- Cross-shard joins and transactions become hard (two-phase commit or sagas).
- Secondary indexes are either local (query every shard) or global (extra writes).
- **Rebalancing** when you add nodes, which is where consistent hashing comes in.

## Consistent hashing

**The problem with `hash(key) mod N`:** go from 4 to 5 servers and about **80% of keys** change servers. For a cache, that's a massive miss storm. For a database, it's a huge migration.

**The idea:** put both servers and keys on a **ring** of hash values (0 to 2³² − 1). Each key belongs to the **first server clockwise** from its position.

```mermaid
flowchart LR
  k1(("key k1")) --> A["Server A"]
  k2(("key k2")) --> B["Server B"]
  k3(("key k3")) --> C["Server C"]
  A -.-> B -.-> C -.-> A
```

- **Add a server:** it takes over only the keys between it and its predecessor, about **1/N of the keys**. Everything else stays put.
- **Remove a server:** only its keys move, to the next server clockwise.

**Virtual nodes:** with only a few servers, the ring arcs are uneven, so one server can own far more keys. Each physical server therefore gets **many points** (e.g. 100–200 virtual nodes) on the ring. This evens out load, and when a server leaves, its load spreads over many servers instead of all landing on one neighbour. You can also give bigger machines more virtual nodes.

**Where it's used:** DynamoDB and Cassandra partitioning, Memcached client libraries, load balancers with session or cache affinity, CDN request routing. (Redis Cluster uses a related idea: 16,384 fixed hash slots that are reassigned between nodes.)

**Implementation sketch (a good LLD follow-up):** keep a sorted map `hash → server`. To find a key's server, `lower_bound(hash(key))`, wrapping around to `begin()`. That's O(log V) for V virtual nodes. In C++, a `std::map<uint32_t, string>` does it.

## How to say it in the interview

> "I'll shard by user_id using consistent hashing with virtual nodes, so adding capacity moves only about 1/N of keys. Each shard is a leader with two followers across availability zones, with semi-synchronous replication so failover doesn't lose acknowledged writes. Read-after-write for a user's own profile goes to the leader, and everything else reads from followers."

## Further reading

- [Amazon's Dynamo](https://www.allthingsdistributed.com/2007/10/amazons_dynamo.html): Werner Vogels on the paper that popularised consistent hashing, quorums and leaderless replication.
- [Consistent Hashing](https://tom-e-white.com/2007/11/consistent-hashing.html): Tom White's short, illustrated explanation, with virtual nodes and code.
- [Sharding](https://github.com/donnemartin/system-design-primer#sharding): System Design Primer: strategies and drawbacks.
- [Master-slave replication](https://github.com/donnemartin/system-design-primer#master-slave-replication): System Design Primer: leader-follower and multi-leader trade-offs.
- [Designing Data-Intensive Applications](https://dataintensive.net/): Chapters 5 and 6 cover replication and partitioning in depth.
