---
day: 3
title: "Prompt patterns: few-shot and structured output"
summary: Few-shot examples teach format and judgment by showing instead of telling. Structured output makes the reply something code can parse reliably.
---

## The problem these patterns solve

A model that's "usually right" in a chat window is not good enough inside a product. You need two things: **consistent behaviour** across thousands of inputs, and **output a program can parse** without breaking. Few-shot prompting targets the first, and structured output targets the second.

## The anatomy of a production prompt

```mermaid
flowchart TD
  S["System: role, rules, constraints"] --> C["Context: retrieved docs, user data"]
  C --> X["Examples: 2-5 input/output pairs"]
  X --> I["Task: the actual input"]
  I --> F["Format: schema or template for the answer"]
```

Clear instructions first, then context, then examples, then the input. Delimit each part clearly (XML-style tags or headings) so the model knows what's an instruction and what's data.

## Few-shot prompting

**Zero-shot:** describe the task. **Few-shot:** describe it *and* show a few worked examples.

```
Classify the support ticket as one of: billing, login, appointment, other.

<example>
Ticket: "I was charged twice for my visit"
Category: billing
</example>
<example>
Ticket: "The app says my session expired every 5 minutes"
Category: login
</example>

Ticket: "{user_ticket}"
Category:
```

**Why it works:** examples show the model the format, the label set, tone, and edge-case judgment that's hard to describe in words.

**Making examples effective:**
- **Diverse:** cover different categories and include tricky edge cases, not five near-duplicates.
- **Representative:** match the real input distribution and style.
- **Balanced:** if 4 of 5 examples are `billing`, the model leans toward `billing`.
- **Order matters a little:** the last examples can have a bigger influence.
- Usually **2–5 examples** are enough. More adds token cost and latency.

**Chain-of-thought:** for reasoning tasks, ask the model to think step by step before answering, or show examples that include the reasoning. It improves accuracy on multi-step problems, but costs output tokens. Keep the reasoning separate from the final answer field so code reads only the answer.

## Structured output

Free text is fragile for code: "Sure! The category is **billing**." breaks a parser. Ask for a machine-readable format and enforce it.

| Level | How | Reliability |
|---|---|---|
| Ask nicely | "Respond in JSON with keys …" | OK, but occasionally breaks |
| Show the schema | Include a JSON Schema and an example | Better |
| **Enforced** | API features like JSON mode, structured outputs or tool calling with a schema | Output is guaranteed to match the schema |

Example schema for the classifier:

```json
{
  "type": "object",
  "properties": {
    "category": { "type": "string", "enum": ["billing", "login", "appointment", "other"] },
    "confidence": { "type": "number", "minimum": 0, "maximum": 1 },
    "reason": { "type": "string" }
  },
  "required": ["category", "confidence"]
}
```

**Always validate anyway.** Parse, validate against the schema, and on failure retry once with the error message, then fall back (e.g. route to a human). A valid schema can still contain a wrong answer, so check values in code where you can.

**Tip:** an `enum` turns open-ended text into a closed set, which makes classification outputs easy to evaluate and route.

## Other patterns worth knowing

| Pattern | What it is |
|---|---|
| Role / system prompt | Sets persona, rules and boundaries for every turn |
| Delimiters | Wrap user-supplied text in tags so instructions and data don't mix (a first defence against prompt injection) |
| Prompt chaining | Split a big task into steps, each its own call: extract → validate → summarize |
| Self-check | A second call asks "does this answer follow the rules?" |
| Prompt templates as code | Version prompts in the repo, review them like code, and test them against a golden set (Day 12) |

## How it shows up in system design

- Treat prompts as **versioned artifacts** with tests, not strings in the code.
- Use **structured output + validation + retry + fallback** for anything that feeds downstream code.
- Low temperature for structured tasks (Day 1).
- In healthcare and fintech, a parsing failure must fail safe: route to a human, never guess.

## How to say it in the interview

> "The triage step uses a versioned prompt with four diverse few-shot examples and returns schema-enforced JSON with an enum category and a confidence. The service validates the output, retries once with the validation error, and routes to a human queue on failure or low confidence. Prompts live in the repo and are regression-tested against a golden set on every change."

## Further reading

- [Prompting best practices](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/claude-prompting-best-practices): Claude docs: examples, XML tags, clear instructions.
- [Structured outputs](https://platform.claude.com/docs/en/build-with-claude/structured-outputs): Claude docs: schema-enforced JSON output.
- [JSON Schema reference](https://json-schema.org/understanding-json-schema/): How to write the schemas you pass to structured output.
- [Language Models are Few-Shot Learners](https://arxiv.org/abs/2005.14165): The GPT-3 paper that introduced in-context few-shot learning.
- [Chain-of-Thought Prompting](https://arxiv.org/abs/2201.11903): The paper showing step-by-step reasoning improves multi-step accuracy.
