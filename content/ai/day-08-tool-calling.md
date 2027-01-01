---
day: 8
title: Tool and function calling
summary: How a model asks your code to do things. The request loop, writing good tool schemas, handling errors, and keeping side effects safe.
---

## The problem tool calling solves

A model can only produce text. It can't look up today's order status or send a message. **Tool calling** lets you describe functions to the model; when it needs one, it returns a **structured request** with the name and arguments. **Your code runs it** and sends the result back.

The model never executes anything. That boundary is where all your control lives.

## The loop

```mermaid
sequenceDiagram
  participant U as User
  participant A as Your app
  participant M as Model
  participant T as Your function
  U->>A: "Where is order 812?"
  A->>M: message + tool definitions
  M-->>A: tool call get_order(id=812)
  A->>A: validate and authorize
  A->>T: get_order(812)
  T-->>A: {status: "shipped"}
  A->>M: tool result
  M-->>A: "It shipped."
  A-->>U: answer
```

The model may ask for several calls, at once or one after another, before answering.

## A tool definition

```json
{
  "name": "get_order",
  "description": "Look up one order by id. Use when the user asks about status or contents. Does not modify anything.",
  "input_schema": {
    "type": "object",
    "properties": {
      "order_id": { "type": "string", "description": "Order id, digits only" }
    },
    "required": ["order_id"]
  }
}
```

Field names differ a little between providers, but all use a name, a description and a JSON Schema.

## Writing tools the model can use well

- **Describe when to use it and when not to.** The description is the model's only documentation.
- **Use few, distinct tools.** Overlapping tools get confused.
- **Make arguments hard to get wrong:** enums, required fields, clear units.
- **Return what's needed, briefly.** A 5,000-row dump wastes context. Filter and paginate.
- **Return errors that help:** `"order_id must be digits"` lets the model correct itself; a stack trace doesn't.
- **Use strict or structured-output modes** where available so arguments match the schema.

## Safety

| Risk | Control |
|---|---|
| Wrong or invented arguments | Validate every call like any untrusted input |
| Acting on another user's data | Authorize with the **caller's** identity, not an id the model supplies |
| Destructive actions | Require human confirmation |
| Duplicate side effects on retry | Idempotency keys |
| Runaway loops | Step limit, timeout, spend limit |
| Prompt injection in tool results | Treat results as data; restrict what can follow |

## Trade-offs

| Approach | Pros | Cons |
|---|---|---|
| Fixed code path | Predictable, cheap, testable | No flexibility |
| Single tool call (routing) | Flexible input, bounded behaviour | One step only |
| Multi-step tool loop | Handles open tasks | More latency, cost and failure modes |

Use the simplest one that solves the task (Day 11 covers the loop as an agent).

## How it shows up in system design

A support assistant is an orchestrator service plus tools backed by existing APIs. Log every call with its arguments and result, set per-tool timeouts, and run a golden set that checks **which tool was chosen with what arguments**, not just the final text.

## How to say it in the interview

> "The model returns a structured call, and my service decides whether to run it. I validate arguments against the schema, authorize with the user's session, require confirmation for anything that changes data, cap the number of steps, and log every call for evaluation."

## Further reading

- [Tool use with Claude](https://platform.claude.com/docs/en/agents-and-tools/tool-use/overview): the request and result flow, with schema examples.
- [Function calling](https://platform.openai.com/docs/guides/function-calling): OpenAI's guide, including strict schemas.
- [Writing effective tools for agents](https://www.anthropic.com/engineering/writing-tools-for-agents): how to design tool names, descriptions and results.
- [OWASP Top 10 for LLM Applications](https://genai.owasp.org/llm-top-10/): includes prompt injection and excessive agency.
