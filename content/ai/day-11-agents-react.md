---
day: 11
title: "Agents: the ReAct loop"
summary: An agent is a model that chooses its next action from what it has observed, in a loop. How ReAct works, when not to use an agent, and the limits every loop needs.
---

## The problem agents solve

Some tasks can't be scripted in advance: "find out why this build fails" needs a search, then a file, then maybe a test run, depending on what turns up. An **agent** lets the model decide the next step using the results so far.

## ReAct: reason, act, observe

```mermaid
flowchart TD
  G["Goal"] --> T["Reason:<br/>what do I need next?"]
  T --> A["Act:<br/>call a tool"]
  A --> O["Observe:<br/>read the result"]
  O --> D{"Done, or out<br/>of budget?"}
  D -->|no| T
  D -->|yes| F["Final answer"]
```

The ReAct paper showed that interleaving reasoning with actions does better than either alone: reasoning chooses better actions, and observations correct the reasoning.

```
Thought: I need the order before I can explain the delay.
Action: get_order(812)
Observation: shipped 3 days ago, carrier CX, tracking 99
Thought: Now check the carrier status.
Action: get_tracking(99)
Observation: held at customs
Answer: Your order is held at customs.
```

With modern tool-calling APIs you don't parse this text yourself: the "action" is a structured tool call (Day 8).

## The loop in pseudocode

```
messages = [system, user_goal]
for step in 1..MAX_STEPS:
    reply = model(messages, tools)
    messages.append(reply)
    if reply has no tool calls: return reply.text
    for call in reply.tool_calls:
        result = run_with_checks(call)     # validate, authorize, timeout
        messages.append(result)
return "Stopped: step limit reached"
```

## Workflow or agent?

| Pattern | How it works | Use when |
|---|---|---|
| Single call | One prompt | It's enough more often than you'd think |
| Chain | Fixed steps in order | Steps are known |
| Router | Pick one of several paths | Distinct request types |
| Plan then execute | Make a plan, carry it out, revise | Long tasks with clear subtasks |
| Agent (ReAct) | Model picks each step | Steps can't be predicted |

Start with the simplest. Agents trade **predictability, cost and latency** for flexibility.

## Failure modes and guards

| Failure | Guard |
|---|---|
| Loops on the same call | Step limit, detect repeats |
| Errors compound over steps | Verify with tests or checks between steps |
| Context fills with old results | Trim or summarize, keep key facts in a notes store |
| Wrong destructive action | Human approval, sandbox |
| Injected instructions in observations | Treat as data, restrict tools, no secrets within reach |
| Runaway cost | Token and time budgets per task |

## Evaluating an agent

Measure **task success rate** first, then steps, cost and latency per success, and whether the right tools were called. Run each task several times, since behaviour varies. Keep full traces: debugging an agent means reading them.

## How it shows up in system design

An orchestrator service with durable state (a long task must survive a restart), a tool layer, a sandbox, an approval queue and a trace store. Long runs are asynchronous jobs (Day 8).

## How to say it in the interview

> "I'd use an agent only where the steps depend on what we find. It runs a reason, act, observe loop with a step and cost budget, tools validated and authorized by my code, approval for irreversible actions, and full tracing. I'd measure task success on a fixed set before and after each change."

## Further reading

- [ReAct: Synergizing Reasoning and Acting in Language Models](https://arxiv.org/abs/2210.03629): the original paper (Yao et al., 2022).
- [Building effective agents](https://www.anthropic.com/engineering/building-effective-agents): workflows versus agents, and when each fits.
- [LLM Powered Autonomous Agents](https://lilianweng.github.io/posts/2023-06-23-agent/): Lilian Weng's overview of planning, memory and tools.
- [Effective context engineering for AI agents](https://www.anthropic.com/engineering/effective-context-engineering-for-ai-agents): keeping long-running loops focused.
