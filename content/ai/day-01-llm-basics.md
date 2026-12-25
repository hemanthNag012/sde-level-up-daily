---
day: 1
title: "LLM basics: tokens, context window, temperature"
summary: What a model actually reads (tokens), how much it can hold at once (context window), and how sampling settings trade determinism for variety.
---

## The problem these concepts explain

When you build on an LLM, three questions come up immediately: *why did it cost that much, why did it forget the start of the conversation, and why does it answer differently each time?* Tokens, the context window and sampling parameters answer all three.

## How an LLM generates text

An LLM is a next-token predictor. Given everything so far, it outputs a **probability distribution over its vocabulary** for the next token, picks one, appends it, and repeats.

```mermaid
flowchart TD
  P["prompt text"] --> T["tokenizer"] --> IDS["token IDs"]
  IDS --> M["transformer"] --> D["probabilities for next token"]
  D --> S["sampler<br/>temperature, top-p"] --> N["next token"]
  N -- "append and repeat" --> M
```

This loop explains a lot: output is generated **one token at a time** (so you can stream it), longer outputs take longer and cost more, and the model can't "go back" and edit what it already said.

## Tokens

A **token** is a chunk of text from the model's vocabulary, often a word, part of a word, or punctuation. Tokenizers like BPE learn common chunks from data.

- Rough rule for English: **1 token ≈ 4 characters ≈ ¾ of a word**. 1,000 tokens ≈ 750 words.
- Code, numbers, non-English text and rare words split into **more** tokens.
- `"unbelievable"` might be `un` + `believ` + `able`.

**Why it matters in practice:**

| Area | Effect |
|---|---|
| **Cost** | APIs bill per input and output token. Output tokens usually cost several times more. |
| **Latency** | Time ≈ time-to-first-token + (output tokens × time per token). Long outputs are slow. |
| **Limits** | Context window and max output are counted in tokens. |
| **Quirks** | Counting letters or doing arithmetic is harder when the model never "sees" characters. |

## Context window

The **context window** is the maximum number of tokens the model can attend to in one call: system prompt + conversation history + documents + tool results + **its own output**.

- Modern models range from tens of thousands to over a million tokens.
- The model is **stateless between API calls**. "Memory" in a chat app is the application re-sending the history each time.
- When history grows past the window, the app must **truncate, summarize or retrieve** (RAG, Day 5).
- Bigger isn't free: cost and latency scale with input length, and recall of details in the middle of very long contexts can drop ("lost in the middle").

**Design implication:** treat context as a budget. Put instructions first, retrieve only the relevant chunks, and summarize old turns.

## Temperature and sampling

After computing the distribution, the sampler chooses a token.

| Setting | What it does | Typical use |
|---|---|---|
| **Temperature** | Scales the logits before softmax. Low (→ 0) sharpens the distribution toward the top token. High (> 1) flattens it. | 0–0.3 for extraction, classification, code. 0.7–1.0 for brainstorming or creative text. |
| **Top-p (nucleus)** | Sample only from the smallest set of tokens whose probabilities add up to p | Cuts off the long tail of unlikely tokens |
| **Top-k** | Sample only from the k most likely tokens | Similar goal, fixed size |
| **Max tokens** | Hard cap on output length | Cost control, and stopping run-ons |
| **Stop sequences** | End generation when a string appears | Structured outputs, agent loops |

Temperature 0 is **close to deterministic, but not guaranteed** to be identical every time, because of batching and floating-point effects on GPUs. Don't build features that assume byte-identical outputs.

Mathematically: `p_i = exp(z_i / T) / Σ exp(z_j / T)`. As T → 0 this approaches argmax. As T grows it approaches uniform.

## How it shows up in system design

- **Cost estimates:** requests/day × (input + output tokens) × price per token. Prompt caching and shorter prompts are real cost levers.
- **Latency budget:** stream tokens to the UI so users see progress, and keep outputs short where you can.
- **Reliability:** use low temperature plus structured output (Day 3) for anything a program will parse.
- **Long conversations:** summarize or retrieve instead of resending everything.

## How to say it in the interview

> "The model is stateless and reads tokens, so context is a budget: I'll send the system prompt, a summary of earlier turns and the top retrieved chunks rather than the whole history. Extraction calls run at temperature 0 with a JSON schema, and the chat replies run around 0.7 and stream to the client to keep perceived latency low."

## Further reading

- [Let's build the GPT Tokenizer](https://www.youtube.com/watch?v=zduSFxRajkE): Andrej Karpathy builds BPE from scratch. The best way to really understand tokens.
- [Context windows](https://platform.claude.com/docs/en/build-with-claude/context-windows): Claude docs: how the context window fills up across turns and tool calls.
- [How to generate text](https://huggingface.co/blog/how-to-generate): Hugging Face: greedy, beam search, temperature, top-k and top-p, with examples.
- [Lost in the Middle](https://arxiv.org/abs/2307.03172): The paper showing models recall the middle of long contexts less well.
