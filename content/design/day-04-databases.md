---
day: 4
title: "Databases: SQL vs NoSQL, indexes, B-trees vs LSM trees"
summary: How to pick a database from access patterns, what an index really costs, and why B-trees favour reads while LSM trees favour writes.
---

## The problem this topic solves

"Which database?" comes up in every design round. The wrong answer is a brand name. The right answer starts from **data shape, access patterns, consistency needs and scale**, and then names a category and a product.

## SQL vs NoSQL

| | Relational (SQL) | NoSQL |
|---|---|---|
| Data model | Tables, fixed schema, joins | Key-value, document, wide-column, graph |
| Transactions | Multi-row **ACID** | Often single-item; some offer more |
| Query flexibility | Ad-hoc queries, joins, aggregates | Designed around known access patterns |
| Scaling | Vertical + replicas; sharding is work | Built to shard horizontally |
| Examples | PostgreSQL, MySQL, Aurora | DynamoDB, Cassandra, MongoDB, Redis, Neo4j |

**NoSQL is four different things:**

| Type | Model | Best for | Example |
|---|---|---|---|
| Key-value | `key → blob` | Sessions, caches, simple lookups | Redis, DynamoDB |
| Document | JSON documents | Flexible, nested entities | MongoDB, Firestore |
| Wide-column | Rows with dynamic columns, partitioned | Massive write volume, time series | Cassandra, Bigtable |
| Graph | Nodes and edges | Relationships, recommendations | Neo4j |

**How to choose:**
- Money, appointments, inventory, anything with **invariants across rows** → **SQL**. Double-entry ledgers need transactions.
- **Huge scale with simple, known access patterns** (lookup by key, append events) → key-value or wide-column.
- **Flexible, nested data** read as a whole (a product with variable attributes) → document.
- Default if unsure: **PostgreSQL**. It scales further than people think, and has JSONB for flexible fields.

In healthcare and fintech interviews, defend SQL for the system of record and use NoSQL for derived, high-volume data (activity feeds, logs, caches).

## Indexes: what they buy and what they cost

Without an index, finding rows means scanning the whole table: O(n). An index is a separate, sorted structure that maps column values to row locations: O(log n) lookups.

| Benefit | Cost |
|---|---|
| Fast lookups, range scans, ORDER BY | Every write also updates each index |
| Can satisfy a query from the index alone ("covering") | Extra storage |
| Enforces uniqueness | More indexes = slower inserts and updates |

**Rules of thumb:**
- Index the columns in your `WHERE`, `JOIN` and `ORDER BY` for frequent queries.
- **Composite index order matters.** `(patient_id, appointment_date)` serves `WHERE patient_id = ?` and `WHERE patient_id = ? AND appointment_date > ?`, but **not** `WHERE appointment_date > ?` alone. It's like a phone book sorted by last name, then first name.
- Low-cardinality columns (e.g. a boolean) rarely benefit alone.
- Check with `EXPLAIN` instead of guessing.

## How storage engines work: B-trees vs LSM trees

This is the "why" behind database performance, and a classic senior-level deep dive.

### B-tree (PostgreSQL, MySQL InnoDB)

A balanced tree of fixed-size **pages** (e.g. 8–16 KB). Each node holds many sorted keys, so the tree is very shallow: about 3–4 levels for billions of rows.

```mermaid
flowchart TD
  R["root: 100 | 200"] --> A["< 100"]
  R --> B["100 to 200"]
  R --> C["> 200"]
  A --> L1["leaf pages with rows / pointers"]
  B --> L2["leaf pages"]
  C --> L3["leaf pages"]
```

- **Reads:** walk root to leaf, ~3–4 page reads, and the top levels are usually cached in memory. Fast and predictable.
- **Writes:** update the page **in place**. A random write to disk, plus a write-ahead log (WAL) entry for crash safety. Page splits happen as data grows.
- **Strengths:** read-heavy workloads, range queries, transactions.

### LSM tree (Cassandra, RocksDB, LevelDB, ScyllaDB)

Log-Structured Merge tree: **never update in place, always append**.

```mermaid
flowchart TD
  W["write"] --> WAL["append to WAL"] --> M["memtable<br/>sorted, in memory"]
  M -- "when full: flush" --> S0["SSTable L0<br/>immutable, sorted"]
  S0 -- "compaction" --> S1["SSTable L1"]
  S1 -- "compaction" --> S2["SSTable L2"]
```

- **Writes:** append to the WAL, insert into an in-memory sorted table. When it's full, flush it as an immutable sorted file (SSTable). All **sequential I/O**, so writes are very fast.
- **Reads:** check the memtable, then SSTables newest to oldest. **Bloom filters** skip files that definitely don't have the key. Reads can touch several files.
- **Compaction:** a background process merges SSTables, dropping overwritten and deleted values (tombstones). It costs CPU and I/O, and is a source of latency spikes.

### Side by side

| | B-tree | LSM tree |
|---|---|---|
| Write pattern | Random, in place | Sequential, append-only |
| Write throughput | Good | **Excellent** |
| Read latency | **Predictable, low** | Can vary (multiple files, compaction) |
| Range scans | Great | Good |
| Space | Some fragmentation | Better compression after compaction |
| Write amplification | Page rewrites | Compaction rewrites |
| Typical fit | OLTP, transactions, read-heavy | Logs, metrics, time series, write-heavy |

## How to say it in the interview

> "Appointments need cross-row invariants, like no double booking, so the system of record is PostgreSQL, with a composite index on (provider_id, slot_start) that also serves the availability range query. The audit event stream is append-heavy and only read by key and time, so it goes to a wide-column store. That's an LSM engine, which makes the sequential writes cheap."

## Further reading

- [Use The Index, Luke](https://use-the-index-luke.com/): Free book on how B-tree indexes really work, including composite index order.
- [PostgreSQL: Indexes](https://www.postgresql.org/docs/current/indexes.html): Official docs: index types, multicolumn indexes, EXPLAIN.
- [RocksDB Overview](https://github.com/facebook/rocksdb/wiki/RocksDB-Overview): How a production LSM engine handles memtables, SSTables and compaction.
- [SQL or NoSQL](https://github.com/donnemartin/system-design-primer#sql-or-nosql): System Design Primer: comparison and the different NoSQL families.
- [Designing Data-Intensive Applications](https://dataintensive.net/): Chapter 3 is the definitive explanation of B-trees vs LSM trees.
