---
day: 2
title: Embeddings and cosine similarity
summary: Embeddings turn text into vectors where similar meaning means nearby points. Cosine similarity measures "nearby" by angle, which is the basis of semantic search and RAG.
---

## The problem embeddings solve

Keyword search fails on meaning. A patient searching *"heart attack"* should find a document that says *"myocardial infarction"*, and *"can't log in"* should match *"authentication error"*. You need a representation where **similar meaning → similar numbers**.

## What an embedding is

An **embedding model** maps a piece of text to a fixed-length vector of floats, e.g. 384, 768, 1536 or 3072 dimensions. It's trained so that texts with similar meaning land **close together** in that space.

```mermaid
flowchart LR
  A["'reset my password'"] --> E["embedding model"]
  B["'forgot login credentials'"] --> E
  C["'pizza near me'"] --> E
  E --> VA["[0.12, -0.40, ...]"]
  E --> VB["[0.10, -0.38, ...]"]
  E --> VC["[-0.71, 0.22, ...]"]
```

`VA` and `VB` are close. `VC` is far from both.

- The vectors aren't human-readable. Individual dimensions don't map to clear concepts.
- **Embeddings from different models are not comparable.** If you switch models, you must re-embed everything.
- The same idea works for images, audio and code, and multimodal models put several in one space.

## Cosine similarity

To compare two vectors, measure the **angle** between them:

`cos(θ) = (A · B) / (‖A‖ × ‖B‖)`

| Value | Meaning |
|---|---|
| 1 | Same direction, very similar |
| 0 | Orthogonal, unrelated |
| −1 | Opposite direction (rare in practice for text embeddings) |

**Why angle instead of distance?** Vector length often reflects things like text length rather than meaning. Cosine ignores length and compares direction only.

**Normalization trick:** if you normalize every vector to length 1 at write time, cosine similarity equals the plain **dot product**, which is cheaper and is what most vector databases optimize for.

```cpp
// Cosine similarity of two equal-length vectors.
#include <vector>
#include <cmath>

double cosine(const std::vector<float>& a, const std::vector<float>& b) {
    double dot = 0, na = 0, nb = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        dot += a[i] * b[i];
        na  += a[i] * a[i];
        nb  += b[i] * b[i];
    }
    if (na == 0 || nb == 0) return 0;          // guard against zero vectors
    return dot / (std::sqrt(na) * std::sqrt(nb));
}
```

Other metrics you'll see: **dot product** (same as cosine for normalized vectors) and **Euclidean (L2) distance** (for normalized vectors, it ranks results the same way as cosine).

## Semantic search in practice

1. **Index time:** split documents into chunks, embed each, store `(vector, text, metadata)` in a vector store.
2. **Query time:** embed the query with the **same model**, find the top-k most similar vectors, and return their chunks.

Scanning every vector is O(N · d). Fine for thousands, too slow for millions. Vector databases use **approximate nearest neighbour** indexes like HNSW (Day 20) to get sub-linear search with a small loss in recall.

## Limitations to mention

- **Exact terms:** embeddings can miss IDs, codes and rare names (a claim number, an ICD-10 code). That's why production systems combine them with keyword search (hybrid search, Day 22).
- **Negation and nuance:** *"not covered by insurance"* and *"covered by insurance"* can land close together.
- **Domain shift:** a general model may cluster medical or financial terms poorly. Evaluate before choosing.
- **Similarity isn't relevance.** A reranker (Day 22) often improves the final ordering.

## How it shows up in system design

- Choose an embedding model on **quality on your own data**, dimensions (storage cost), latency and price.
- Store the **model name and version** with each vector so re-embedding can be planned.
- Embedding is a batch job at ingestion and a per-request call at query time, so cache query embeddings for repeated queries.

## How to say it in the interview

> "I'll embed document chunks with one model, normalize the vectors and store them with metadata in a vector index, so retrieval is a top-k dot-product search via HNSW. Because embeddings miss exact identifiers like claim numbers, I'll combine it with BM25 keyword search and rerank the merged results."

## Further reading

- [The Illustrated Word2vec](https://jalammar.github.io/illustrated-word2vec/): Jay Alammar's visual intro to why embeddings capture meaning.
- [Sentence-BERT](https://arxiv.org/abs/1908.10084): The paper behind modern sentence embeddings compared with cosine similarity.
- [MTEB Leaderboard](https://huggingface.co/spaces/mteb/leaderboard): Benchmark for comparing embedding models on retrieval and other tasks.
