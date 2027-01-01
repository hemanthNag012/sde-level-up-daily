---
day: 6
title: CAP, consistency models, quorum
summary: What replicas are allowed to disagree about, what you give up during a network partition, and how R + W > N buys fresher reads.
---

## The problem this solves

Day 5 made copies of the data for availability and read scaling. Copies raise a hard question: **after a write, what will the next read see?** The answer depends on how replicas coordinate, and on what the system does when they can't talk to each other.

## CAP, stated correctly

- **C (consistency):** here it means *linearizability*: the system behaves as if there is one copy, and every read sees the latest completed write.
- **A (availability):** every request to a non-failed node gets a non-error response.
- **P (partition tolerance):** the system keeps working when the network drops messages between nodes.

Partitions happen whether you like them or not, so the real choice is: **during a partition, do you refuse some requests (CP) or answer with possibly stale data (AP)?**

```mermaid
flowchart TD
  W["Write x = 2 reaches replica A"] --> P{"Link A to B is broken.<br/>A read arrives at B."}
  P -->|"CP: refuse or wait"| E["Error or timeout,<br/>never stale"]
  P -->|"AP: answer anyway"| S["Returns old x = 1,<br/>repairs later"]
```

**PACELC** completes the picture: *if* there is a **P**artition choose **A** or **C**, **E**lse choose **L**atency or **C**onsistency. Most of the time there is no partition, and the everyday trade-off is that stronger consistency costs round trips.

## Consistency models, strongest to weakest

| Model | Guarantee | Example where you need it |
|---|---|---|
| Linearizable | Acts like a single copy, in real-time order | Locks, leader election, unique usernames |
| Sequential | Everyone sees one order, not necessarily real-time | Replicated state machines |
| Causal | Causes are seen before effects | A reply never appears before its comment |
| Read-your-writes | You see your own updates | Profile edit, then reload |
| Monotonic reads | You never go back in time | Refreshing a feed doesn't lose items |
| Eventual | Replicas converge if writes stop | Like counts, view counters, DNS |

The session guarantees in the middle are often enough, and cheap: pin a user to one replica, or remember the version they last saw and only read from replicas that have reached it.

## Quorum reads and writes

With **N** replicas, a write waits for **W** acknowledgements and a read asks **R** replicas. If **R + W > N**, every read set overlaps every write set in at least one replica.

```mermaid
sequenceDiagram
  participant C as Coordinator
  participant A as Replica A
  participant B as Replica B
  participant D as Replica C
  C->>A: write v2
  C->>B: write v2
  C--xD: write v2 (lost)
  A-->>C: ok
  B-->>C: ok, W = 2 reached
  C->>B: read
  C->>D: read
  B-->>C: v2
  D-->>C: v1
  Note over C: R = 2, newest version wins, repair C
```

| N=3 setting | Behaviour | Good for |
|---|---|---|
| W=2, R=2 | Balanced, survives one replica down | Default for most data |
| W=3, R=1 | Fast reads, writes fail if any replica is down | Read-heavy, rarely written |
| W=1, R=3 | Fast writes, slow reads | Write-heavy ingestion |
| W=1, R=1 | Fastest, may read stale data | Metrics, caches |

**Quorum overlap is not the same as linearizability.** Concurrent writes, a partially failed write, or *sloppy quorums* with hinted handoff (writes parked on a stand-in node) can still produce surprising reads.

## Resolving conflicting writes

| Technique | How | Catch |
|---|---|---|
| Last write wins | Highest timestamp survives | Silently drops data, and clocks drift |
| Version vectors | Detect that two writes were concurrent | The application must merge |
| CRDTs | Data types that merge automatically (counters, sets) | Only some shapes of data |
| Single leader | All writes for a key go through one node | Failover needed |
| Consensus (Raft, Paxos) | A majority agrees on one ordered log | Extra round trips, needs a majority alive |

## Trade-offs

| Choice | You get | You pay |
|---|---|---|
| Strong consistency | Simple application logic | Higher latency, unavailable in a minority partition |
| Eventual consistency | Low latency, stays up | Stale reads and conflict handling in your code |
| Synchronous replication | No acknowledged data lost on leader failure | Slow replica slows every write |
| Asynchronous replication | Fast writes | Recent writes can be lost on failover |

## How it shows up in system design

Decide **per piece of data**, not per system:

- **Money, inventory, bookings:** strong consistency (a transaction or a conditional write).
- **Feeds, counters, recommendations:** eventual is fine.
- **A user's own settings:** read-your-writes.

## How to say it in the interview

> "Partitions will happen, so the question is what this data should do during one. For the balance I'd reject writes on the minority side rather than risk a double spend. For the activity feed I'd stay available and accept a few seconds of staleness. With three replicas I'd use W=2 and R=2 so reads overlap the latest successful write, and I'd give users read-your-writes by tracking the version they wrote."

## Further reading

- [Please stop calling databases CP or AP](https://martin.kleppmann.com/2015/05/11/please-stop-calling-databases-cp-or-ap.html): Martin Kleppmann on what CAP really says.
- [Consistency Models](https://jepsen.io/consistency): Jepsen's map of the models and how they relate.
- [Dynamo: Amazon's Highly Available Key-value Store](https://www.allthingsdistributed.com/files/amazon-dynamo-sosp2007.pdf): quorums, sloppy quorums and version vectors in practice.
- [The Raft consensus algorithm](https://raft.github.io/): an animated explanation of leader election and log replication.
