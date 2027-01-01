---
day: 12
title: "LLM evaluation: golden sets, LLM-as-judge"
summary: How to know whether a prompt or model change made things better. Building a golden set, choosing graders, checking the judge, and gating releases.
---

## The problem evaluation solves

Outputs vary from run to run and there are many acceptable answers, so "I tried a few and they looked good" misses regressions. An **evaluation** is a repeatable test: fixed inputs, clear grading, a score you can compare.

## Golden sets

A golden set is a collection of inputs with what a good result looks like.

- Start with 30–100 cases from **real** usage, with private data removed.
- Include easy, hard, edge and **should-refuse** cases.
- Add every production failure you find.
- Store expected facts or criteria, not only one exact answer.
- Version it with the code, and keep some cases aside that you never tune against.

## Graders, cheapest first

| Grader | Checks | Notes |
|---|---|---|
| Code | Exact match, JSON schema, must contain, tool and arguments | Fast, deterministic. Use whenever possible |
| Similarity | Embedding closeness to a reference | Rough; misses negations |
| LLM-as-judge | Faithfulness, relevance, tone, completeness | Flexible, needs checking |
| Human | Anything subtle | Slow and costly; the reference point |

## LLM-as-judge

```mermaid
flowchart LR
  G[("Golden set")] --> R["Run the system"] --> J["Judge model<br/>+ rubric"] --> S["Scores"] --> C{"Worse than<br/>the baseline?"}
  C -->|yes| B["Block and inspect"]
  C -->|no| P["Release"]
```

A usable judge prompt grades **one criterion** with a clear pass or fail:

```
Criterion: every claim in the answer is supported by the sources.
Sources: <sources>…</sources>
Answer: <answer>…</answer>
First list each claim and whether a source supports it.
Then output PASS or FAIL.
```

| Judge bias | Mitigation |
|---|---|
| Prefers the first option | Swap the order and compare |
| Prefers longer answers | Say length is not a criterion |
| Favours its own style | Use a different model where possible |
| Vague scores (1–10) | Binary or a short scale with examples |

**Validate the judge:** have people label a sample and measure agreement, including how often it passes bad answers. Re-check when the judge model changes.

## Offline and online

- **Offline:** run the golden set on every change to prompt, model or retrieval.
- **Online:** thumbs up and down, escalation rate, task completion, latency and cost, plus sampled traces graded continuously. A/B test larger changes.

For RAG, score retrieval and generation separately (Day 5). For agents, score task success over several runs (Day 11).

## Trade-offs

A larger set gives more confidence but costs more per run. With 50 cases, one case is 2 points, so don't celebrate a 2-point change. Look at **which** cases flipped, not only the average.

## How it shows up in system design

An evaluation service: dataset store, runner, graders, result history and a CI gate. You design one fully on Day 40.

## How to say it in the interview

> "I build a golden set from real cases, including ones the system should refuse. Deterministic checks first, then an LLM judge with a narrow pass or fail rubric that I've validated against human labels. The run gates every prompt or model change, and production samples feed new cases back in."

## Further reading

- [Your AI Product Needs Evals](https://hamel.dev/blog/posts/evals/): Hamel Husain on building evaluation from real failures.
- [Judging LLM-as-a-Judge with MT-Bench and Chatbot Arena](https://arxiv.org/abs/2306.05685): the paper on judge quality and biases.
- [Define success criteria and build evaluations](https://platform.claude.com/docs/en/test-and-evaluate/develop-tests): choosing criteria and grading methods.
- [OpenAI Evals](https://github.com/openai/evals): an open-source framework and examples.
