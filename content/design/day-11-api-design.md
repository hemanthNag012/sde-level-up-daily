---
day: 11
title: "API design: REST vs GraphQL, pagination, idempotency keys"
summary: Define the contract clients depend on. Choosing a style, paging through large sets correctly, making retries safe, and changing an API without breaking callers.
---

## The problem this solves

An API is a promise that is expensive to change. Good design makes common calls simple, survives retries and network failures, performs at scale, and can evolve without breaking clients.

## REST and GraphQL

```mermaid
flowchart LR
  subgraph REST
    C1["Client"] --> U["/users/7"]
    C1 --> O["/users/7/orders"]
    C1 --> I["/orders/9/items"]
  end
  subgraph GraphQL
    C2["Client"] -->|"one query,<br/>chosen fields"| G["/graphql"]
    G --> R["Resolvers"] --> S["Services and DBs"]
  end
```

| | REST | GraphQL |
|---|---|---|
| Shape | Resources and HTTP verbs | A typed schema, client picks fields |
| Fetching | Can over- or under-fetch | One round trip for nested data |
| HTTP caching | Natural for GET | Harder; persisted queries help |
| Errors | Status codes | Often 200 with an `errors` array |
| Cost control | Per endpoint | Depth and complexity limits needed |
| Best for | Public APIs, simple resources, files | Many clients with different data needs |

**The N+1 problem** in GraphQL: a list of 50 orders triggers 50 customer lookups. A **DataLoader** batches them into one per request.

**gRPC** is the third option: binary, typed, streaming, common between internal services.

## REST basics worth getting right

- Nouns for resources: `POST /orders`, `GET /orders/{id}`.
- `GET` is safe; `PUT` and `DELETE` are idempotent; `POST` is not.
- 201 created, 202 accepted, 400 bad input, 401 not authenticated, 403 not allowed, 404 missing, 409 conflict, 429 rate limited.
- One consistent error body with a stable code.

## Pagination

| Style | Request | Problem or benefit |
|---|---|---|
| Offset | `?limit=20&offset=10000` | Scans and discards 10,000 rows; items shift when data changes |
| Cursor | `?limit=20&after=eyJ…` | Seeks by index; stable under inserts; no jumping to page 500 |

A cursor encodes the last sort key. Sort by something **unique**:

```sql
SELECT * FROM orders
WHERE (created_at, id) < (:last_created_at, :last_id)
ORDER BY created_at DESC, id DESC
LIMIT 20;
```

Always set a maximum page size.

## Idempotency keys

A client times out. Did the payment happen? Retrying may charge twice. The client sends a unique key with the request and reuses it on retry.

```mermaid
sequenceDiagram
  participant C as Client
  participant A as API
  participant D as DB
  C->>A: POST /payments, Idempotency-Key k1
  A->>D: insert k1 (unique), run payment, store response
  A--xC: response lost
  C->>A: same POST, same k1
  A->>D: k1 exists
  A-->>C: stored response
```

Details that matter:
- The key insert must be **atomic** (unique constraint), so two concurrent retries don't both run.
- Store a hash of the request, and reject the same key with a different body.
- While the first attempt is still running, answer 409 or ask the client to retry later.
- Expire keys after a set period, for example 24 hours.

## Evolving without breaking

Add optional fields, never rename or repurpose. In REST, version only for breaking changes (`/v2`). In GraphQL, mark fields `@deprecated`, watch their usage, then remove.

## Trade-offs

Flexibility moves work to the server: GraphQL simplifies clients but needs query limits, batching and field-level authorization. REST is predictable and cacheable but may need extra endpoints per screen.

## How it shows up in system design

Step 3 of the framework. Write three or four endpoints, say how lists paginate, which writes are idempotent, and how callers are authenticated.

## How to say it in the interview

> "I'll expose REST for the public API: POST to create with an Idempotency-Key, cursor pagination on lists, and consistent errors. If several clients needed very different nested data I'd put GraphQL in front, with DataLoader batching and query complexity limits."

## Further reading

- [Designing robust and predictable APIs with idempotency](https://stripe.com/blog/idempotency): Stripe on retries and idempotency keys.
- [GraphQL: Pagination](https://graphql.org/learn/pagination/): cursors and the connection pattern.
- [We need tool support for keyset pagination](https://use-the-index-luke.com/no-offset): why OFFSET hurts and what to do instead.
- [Google API design guide](https://docs.cloud.google.com/apis/design): resource naming, methods and errors.
