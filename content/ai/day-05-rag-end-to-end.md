---
day: 5
title: "RAG end to end: ingest, chunk, embed, retrieve, generate"
summary: Retrieval-augmented generation grounds an LLM in your own documents. The full pipeline, the design choices at each stage, and how to evaluate and secure it.
---

## The problem RAG solves

LLMs don't know your private data (policies, patient handbooks, internal runbooks), their knowledge has a cutoff, and they can **hallucinate** confident wrong answers. Fine-tuning is expensive and still doesn't give citations.

**RAG** solves it at request time: *retrieve* the most relevant pieces of your documents and put them in the prompt, so the model answers **from them**, with sources.

## The pipeline

```mermaid
flowchart TB
  subgraph OFF["Offline: ingestion"]
    D["Documents<br/>PDF, HTML, DB"] --> P["Parse + clean"] --> C["Chunk"] --> E["Embed"] --> V[("Vector index<br/>+ metadata")]
  end
  subgraph ON["Online: per query"]
    Q["User question"] --> QE["Embed query<br/>(+ rewrite)"] --> R["Retrieve top-k<br/>(+ keyword, filters)"] --> RR["Rerank"] --> G["Generate with<br/>citations"] --> A["Answer"]
  end
  V --> R
```

## 1. Ingest

- **Sources:** PDFs, web pages, wikis, tickets, database rows.
- **Parse well.** Tables, headers and multi-column PDFs are where quality is lost. Garbage in, garbage retrieved.
- **Keep metadata:** source, title, section, date, owner, **access permissions**. You'll filter and cite with these.
- **Keep it fresh:** incremental re-ingestion on change (webhooks or scheduled sync), deletes included, and a content hash to skip unchanged documents.

## 2. Chunk

Documents are too long to embed or retrieve whole, so split them into chunks.

| Choice | Typical value | Trade-off |
|---|---|---|
| Size | 200–800 tokens | Small = precise but loses context. Large = more context but noisier and costlier. |
| Overlap | 10–20% | Prevents a key sentence from being split across a boundary |
| Boundaries | Headings, paragraphs, sentences | Respecting structure beats fixed character counts |

Store each chunk with its document's title and section heading, so a chunk like "It must be filed within 30 days" keeps the context of *what* must be filed. Day 6 covers chunking strategies in depth.

## 3. Embed

- Embed every chunk with one embedding model (Day 2) and normalize the vectors.
- Store `(vector, chunk text, metadata, model version)`.
- Batch the embedding calls at ingestion, since it's the expensive offline step.

## 4. Retrieve

- Embed the user's question with the **same** model and get the top-k nearest chunks (k ≈ 5–20).
- **Metadata filters** before or during search: by tenant, document type, date, and **the user's permissions**.
- **Hybrid search:** combine vector similarity with keyword search (BM25) to catch exact terms like plan codes or drug names (Day 22).
- **Query rewriting:** turn a follow-up like "what about for dependents?" into a standalone query using the chat history.
- **Rerank:** a cross-encoder reranker scores each (query, chunk) pair more accurately than vector similarity alone, so retrieve ~20 chunks and keep the best ~5.

## 5. Generate

Build the prompt from the instructions, the retrieved chunks (with IDs) and the question:

```
You answer questions using ONLY the sources below.
If the sources don't contain the answer, say you don't know.
Cite sources as [S1], [S2] after each claim.

<sources>
<source id="S1" title="Member handbook, section 4.2">...</source>
<source id="S2" title="Claims FAQ">...</source>
</sources>

Question: {question}
```

- **Grounding rules:** answer only from sources, say "I don't know" otherwise.
- **Citations:** map `[S1]` back to the document links in the UI, so users can verify.
- Low temperature (Day 1), streamed to the client.

## Evaluating a RAG system

Measure retrieval and generation **separately**, or you won't know which one failed.

| Stage | Metric | Question it answers |
|---|---|---|
| Retrieval | Recall@k, MRR | Did the right chunk make the top k? |
| Generation | Faithfulness / groundedness | Is every claim supported by the retrieved sources? |
| Generation | Answer relevance | Does it actually answer the question? |
| End to end | Correctness vs a golden set | Is it right? |
| Ops | Latency, cost per query, "I don't know" rate | Is it usable and affordable? |

Build a **golden set** of real questions with known answers and source documents, and run it on every change to chunking, models or prompts (Day 12).

## Security and compliance (important for healthcare and fintech)

- **Permission-aware retrieval:** filter by the user's access rights *at retrieval time*. Never retrieve a document the user can't open and hope the model won't mention it.
- **PII / PHI:** decide what may be indexed, redact where needed, and keep audit logs of who asked what and what was retrieved (Day 18).
- **Prompt injection via documents:** a retrieved page can contain "ignore previous instructions". Delimit sources, tell the model they're data, and never give the generation step tools with side effects without checks.
- **Data residency and retention** for both the vector store and LLM logs.

## Common failure modes

| Symptom | Likely cause | Fix |
|---|---|---|
| Answer is wrong but confident | Retrieval missed the right chunk | Better chunking, hybrid search, reranking |
| "I don't know" too often | k too small, chunks too small, strict filters | Tune k and chunk size, check filters |
| Right chunk retrieved, wrong answer | Prompt or model issue, conflicting sources | Stronger grounding rules, show dates, rerank |
| Stale answers | Ingestion not updating or deleting | Incremental sync with deletes |
| Slow | Too many chunks, big model | Rerank to fewer chunks, cache, smaller model for simple queries |

## How to say it in the interview

> "Offline, I parse documents, chunk them on headings at around 500 tokens with overlap, embed them and store vectors with metadata, including permissions. Online, I rewrite the question, run hybrid vector and keyword retrieval filtered by the user's permissions, rerank to the top 5, and generate with instructions to answer only from the sources and cite them. I evaluate retrieval recall and answer faithfulness separately against a golden set."

You'll design a full version of this, a RAG assistant over medical documents, on Day 31.

## Further reading

- [Retrieval-Augmented Generation for Knowledge-Intensive NLP Tasks](https://arxiv.org/abs/2005.11401): The original RAG paper (Lewis et al., 2020).
- [Contextual Retrieval](https://www.anthropic.com/news/contextual-retrieval): Anthropic: adding chunk context plus hybrid search and reranking to cut retrieval failures.
- [Retrieval Augmented Generation series](https://www.pinecone.io/learn/series/rag/): Pinecone: practical guides to chunking, hybrid search and reranking.
- [Ragas](https://docs.ragas.io/): An open-source framework for measuring faithfulness, relevance and retrieval quality.
- [OWASP Top 10 for LLM Applications](https://genai.owasp.org/llm-top-10/): Security risks including prompt injection and data leakage in RAG.
