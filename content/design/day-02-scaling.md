---
day: 2
title: "Scaling: vertical vs horizontal, load balancers, stateless services"
summary: How systems grow from one server to a fleet, why statelessness is the prerequisite, and what a load balancer actually decides.
---

## The problem scaling solves

One server has finite CPU, memory, network and disk. When traffic outgrows it, latency climbs, then requests fail. Scaling is about adding capacity **without** a rewrite, and ideally without downtime.

## Vertical scaling (scale up)

Give the machine more: more cores, more RAM, faster disks.

| Pros | Cons |
|---|---|
| No code changes | Hard ceiling (the biggest machine available) |
| No distributed-systems complexity | Cost grows faster than capacity at the top end |
| Strong consistency is trivial (one box) | **Single point of failure** |
| Great for databases early on | Upgrades often need downtime |

**When it's right:** early-stage products, and stateful components like a primary database, where scaling up buys years before sharding is needed. Say this in interviews. "Scale the DB vertically first, shard later" is a mature answer.

## Horizontal scaling (scale out)

Add more machines and spread the load.

| Pros | Cons |
|---|---|
| Near-linear capacity growth | Needs a load balancer |
| Fault tolerance (lose one of N) | State must live elsewhere |
| Rolling deploys, no downtime | Distributed problems: consistency, partial failures |
| Commodity hardware, autoscaling | More moving parts to operate |

```mermaid
flowchart LR
  subgraph V["Vertical"]
    B1["1 big server"]
  end
  subgraph H["Horizontal"]
    LB["Load balancer"] --> s1["server"]
    LB --> s2["server"]
    LB --> s3["server"]
  end
```

## Statelessness: the prerequisite for scaling out

A service is **stateless** when any instance can serve any request, because nothing about a user lives in that instance's memory or local disk between requests.

**What breaks if servers keep state?** User A logs in on server 1, which keeps their session in memory. The next request lands on server 2, and they're logged out. Server 1 crashes, and every session on it disappears.

**How to make services stateless:**

| State | Where it goes instead |
|---|---|
| Sessions | Signed tokens (JWT) the client sends, or a shared store like Redis |
| Uploaded files | Object storage (S3, Blob) |
| Caches | Distributed cache (Redis, Memcached) |
| Background work | A queue (SQS, Kafka) consumed by workers |
| Durable data | The database |

**Sticky sessions** (the LB pins a user to one server) are a workaround, not a solution. They cause uneven load, and failover still loses sessions.

Your Next.js SSR work, which moved logins and sensitive APIs behind the server, is a good talking point: the session/token handling has to work across many SSR instances behind a load balancer.

## Load balancers: what they decide

A load balancer spreads requests across healthy instances and hides individual servers from clients.

**L4 vs L7:**

| | L4 (transport) | L7 (application) |
|---|---|---|
| Sees | IP + port, TCP/UDP | HTTP: path, headers, cookies |
| Can route by | Connection | URL, header, user, version |
| Speed | Faster, less work | More CPU, more features |
| Examples | AWS NLB | AWS ALB, NGINX, Envoy, an API gateway |

**Algorithms:**

| Algorithm | How it works | Good when |
|---|---|---|
| Round robin | Next server in turn | Equal servers, similar requests |
| Weighted round robin | Bigger servers get more | Mixed instance sizes |
| Least connections | Fewest open connections | Long-lived or uneven requests (WebSockets) |
| Least response time | Fastest recent responder | Latency-sensitive services |
| Consistent hashing | Hash of a key → server | Cache affinity (see Day 5) |

**Health checks:** the LB pings `/health` and removes failing instances. Distinguish *liveness* (process is up) from *readiness* (it can take traffic: DB connected, warmed up). Serving traffic before you're ready causes spikes of errors on deploy.

**The LB itself must not be a single point of failure:** run it as a redundant pair or use a managed LB, and put DNS or anycast in front.

## Scaling the layers, end to end

```mermaid
flowchart LR
  U["Users"] --> CDN["CDN<br/>static + cacheable"]
  CDN --> LB["Load balancer"]
  LB --> A1["App"] & A2["App"] & A3["App"]
  A1 & A2 & A3 --> R[("Redis cache")]
  A1 & A2 & A3 --> P[("DB primary")]
  P --> RR[("Read replicas")]
  A1 & A2 & A3 --> Q["Queue"] --> W["Workers"]
```

Each layer scales differently:
- **CDN:** absorbs static and cacheable traffic before it reaches you.
- **App tier:** stateless, scales horizontally behind the LB, autoscaled on CPU or request count.
- **Cache:** cuts DB reads (Day 3).
- **Database:** vertical first, then read replicas, then sharding (Days 4–5).
- **Queue + workers:** moves slow work off the request path (Day 8).

## Autoscaling basics

- Scale on a metric that tracks load: CPU, request rate, queue depth.
- Scale out fast, scale in slowly, to avoid flapping.
- Keep a minimum of at least 2 instances across availability zones.
- Cold starts are real. Warm pools or predictive scaling help for spiky traffic.

## How to say it in the interview

> "I'll keep the app tier stateless, with sessions in signed tokens or Redis and files in object storage, so it can scale horizontally behind an L7 load balancer with health checks. The database I'll scale vertically first, add read replicas for the read-heavy path, and shard only when write volume demands it."

## Further reading

- [Load balancer](https://github.com/donnemartin/system-design-primer#load-balancer): System Design Primer: L4 vs L7, active-passive vs active-active.
- [Horizontal scaling](https://github.com/donnemartin/system-design-primer#horizontal-scaling): System Design Primer: scaling out and its drawbacks.
- [The Twelve-Factor App: Processes](https://12factor.net/processes): Why app processes should be stateless and share-nothing.
- [Load Balancing at the Frontend](https://sre.google/sre-book/load-balancing-frontend/): Google SRE book: DNS and edge load balancing at Google scale.
- [Load Balancing in the Datacenter](https://sre.google/sre-book/load-balancing-datacenter/): Google SRE book: health checks, subsetting and balancing policies.
