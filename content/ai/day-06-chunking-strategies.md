---
day: 6
title: Chunking strategies and their trade-offs
summary: How you split documents decides what retrieval can find. Fixed, recursive, structure-aware, semantic, parent-child and contextual chunking, and how to pick with measurements.
---

## The problem chunking solves

In a RAG system (Day 5) you embed and retrieve **chunks**, not whole documents. A chunk has two jobs that pull in opposite directions:

- **Be found:** small and about one thing, so its embedding is sharp.
- **Be useful:** big enough that the model has the context to answer.

A 2,000-token chunk covers five topics and its vector matches none of them well. A 50-token chunk matches precisely and says "it must be filed within 30 days" without saying what "it" is.

## The main strategies

```mermaid
flowchart TD
  D["Document"] --> Q{"Has useful structure?<br/>headings, functions, rows"}
  Q -->|yes| S["Structure-aware split"]
  Q -->|no| R["Recursive split:<br/>paragraph, sentence, word"]
  S --> L{"Section still too long?"}
  L -->|yes| R
  L -->|no| C["Add title + heading path"]
  R --> C
  C --> E["Embed and index"]
```

| Strategy | How it splits | Strength | Weakness |
|---|---|---|---|
| Fixed size | Every N tokens, with overlap | Trivial and predictable | Cuts sentences and tables in half |
| Recursive | Paragraphs, then sentences, then words, until it fits | A solid default for prose | Ignores document meaning |
| Structure-aware | Headings, Markdown, HTML, code functions, table rows | Chunks match how authors organized ideas | Needs a good parser per format |
| Semantic | New chunk where neighbouring sentence embeddings differ a lot | Topic-pure chunks | Extra embedding cost, threshold tuning |
| Sentence window | Embed one sentence, return it with its neighbours | Precise match, enough context | More entries in the index |
| Parent-child | Embed small children, return the parent section | Same idea, structured | Parents can blow the token budget |
| Contextual | Prepend a short generated description of where the chunk sits | Fixes "it" and "this policy" | One LLM call per chunk at ingestion |
| Late chunking | Run a long-context embedding model over the whole text, then pool per chunk | Each vector carries document context | Needs a model that supports it |

## A baseline splitter with overlap

The core of fixed-size chunking is a window that moves by `size − overlap`:

```cpp
vector<vector<string>> chunk(const vector<string>& tokens, size_t size, size_t overlap) {
    vector<vector<string>> out;
    if (size == 0 || overlap >= size) return out;     // overlap >= size would never advance
    for (size_t start = 0; start < tokens.size(); start += size - overlap) {
        size_t end = min(start + size, tokens.size());
        out.emplace_back(tokens.begin() + start, tokens.begin() + end);
        if (end == tokens.size()) break;
    }
    return out;
}
```

It's the sliding window from Day 3 with a fixed step.

## Trade-offs: size and overlap

| Setting | Small (100–300 tokens) | Large (600–1,000 tokens) |
|---|---|---|
| Retrieval precision | High | Lower |
| Context per hit | Thin | Rich |
| Index size and cost | More vectors | Fewer vectors |
| Prompt tokens | You can afford more hits | Fewer hits fit |

Overlap of about 10–20% protects sentences on a boundary, but it duplicates text, so near-identical chunks can crowd the top-k. De-duplicate or merge neighbours before building the prompt.

## Special content

- **Tables:** keep a table whole, or repeat the header row in every piece.
- **Code:** split on functions and classes, and keep the file path and signature.
- **Q&A and tickets:** one question with its answer per chunk.
- **Slides and PDFs:** check the extracted reading order first. No chunker repairs scrambled text.

## How it shows up in system design

Chunking is an **ingestion** decision, so changing it means re-embedding the corpus. Store the chunker version with every vector, build the new index beside the old one, compare, then switch.

Evaluate it like any other change: take a golden set of questions with known source passages and measure **recall@k** and tokens retrieved per strategy. Pick the smallest setup that reaches your target.

## How to say it in the interview

> "I'd start with structure-aware splitting on headings, fall back to recursive splitting for long sections, aim for a few hundred tokens with a small overlap, and attach the title and heading path. If retrieval recall on the golden set is low because chunks lose context, I'd try parent-child or contextual chunking, and measure the gain against the extra ingestion cost."

## Further reading

- [Chunking Strategies for LLM Applications](https://www.pinecone.io/learn/chunking-strategies/): Pinecone's overview with examples of each strategy.
- [Contextual Retrieval](https://www.anthropic.com/news/contextual-retrieval): adding chunk context before embedding and keyword indexing.
- [Late Chunking](https://arxiv.org/abs/2409.04701): the paper on embedding first and splitting afterwards.
- [Evaluating Chunking Strategies for Retrieval](https://www.trychroma.com/research/evaluating-chunking): Chroma's measurements across strategies and sizes.
