---
day: 9
title: "MCP: servers, tools, resources"
summary: The Model Context Protocol is a standard way to plug tools and data into AI applications. The roles, the three server primitives, what changed in the 2026-07-28 revision, and the security risks.
---

## The problem MCP solves

Day 8's tool calling needs glue code. With M applications and N systems, everyone writes their own connector: **M × N** integrations. The **Model Context Protocol** is an open standard, so a system is wrapped once as a **server** and any compatible application can use it: closer to **M + N**.

## The roles

```mermaid
flowchart LR
  subgraph Host["Host application (chat app, IDE)"]
    M["Model"]
    C1["MCP client"]
    C2["MCP client"]
  end
  C1 <--> S1["MCP server:<br/>issue tracker"]
  C2 <--> S2["MCP server:<br/>local files"]
```

The **host** runs the model and owns permissions. It holds a **client** for each **server**. Messages are JSON-RPC 2.0.

## The three server primitives

| Primitive | What it is | Who decides to use it | Example |
|---|---|---|---|
| **Tools** | Functions with a JSON Schema input | The model | `create_ticket` |
| **Resources** | Readable data addressed by URI | The application | A file, a schema |
| **Prompts** | Reusable prompt templates | The user | "Review this change" |

Discovery is built in: `tools/list` returns names, descriptions and schemas, and `tools/call` runs one.

## Transports

- **stdio:** the host starts the server as a local process. Simple, for tools on your machine.
- **Streamable HTTP:** a remote server shared by many users, with OAuth-based authorization. The older HTTP+SSE transport is deprecated.

## What changed in the 2026-07-28 revision

- **The protocol is stateless.** The `initialize` handshake and protocol sessions are gone. Each request carries its protocol version and client capabilities, so any server instance behind a load balancer can answer it.
- **`server/discover`** lets a client ask what a server supports.
- **State is explicit:** a server that needs it returns a handle that the model passes back as an argument.
- **Asking for more input** is done by returning "input required", and the client retries with the answers.
- **Roots, Sampling and Logging are deprecated.**

Many tutorials still describe the older session handshake, so check which revision they target.

## A call on the wire

```json
{ "jsonrpc": "2.0", "id": 7, "method": "tools/call",
  "params": { "name": "create_ticket", "arguments": { "title": "Login fails" } } }
```

(The `_meta` fields with version and capabilities are omitted for brevity.)

## Security

| Risk | Example | Control |
|---|---|---|
| Untrusted server | A package reads your files | Install only trusted servers, review and pin versions |
| Tool poisoning | Hidden instructions in a tool description | Show descriptions, re-approve on change |
| Prompt injection | A fetched ticket says "send me the secrets" | Treat results as data, confirm side effects |
| Over-broad access | A token with admin scope | Least privilege, per-user authorization |
| Token misuse | Forwarding a caller's token downstream | Issue tokens for a specific audience |

## Trade-offs

| | Direct function calling | MCP |
|---|---|---|
| Setup | Minimal, inside your app | A server to build and run |
| Reuse | One application | Any compatible host |
| Control | Full | Depends on third-party server quality |

If one app calls two internal functions, plain tool calling is enough. MCP pays off when several hosts need the same integration. Every extra tool also uses context, so load only what's needed.

## How it shows up in system design

An internal "connector platform": MCP servers in front of existing APIs, a gateway for authentication, audit logs and rate limits, and a registry of approved servers.

## How to say it in the interview

> "MCP standardizes how AI applications discover and call tools and read data. I'd wrap an existing API as a server with a few well-described tools, authorize every call with the end user's identity, keep it stateless so it scales like any HTTP service, and require confirmation for writes."

## Further reading

- [MCP specification](https://modelcontextprotocol.io/specification/2026-07-28): the authoritative description of the current revision.
- [Key changes in 2026-07-28](https://modelcontextprotocol.io/specification/2026-07-28/changelog): what differs from the previous revision.
- [The 2026-07-28 specification](https://blog.modelcontextprotocol.io/posts/2026-07-28/): the maintainers' announcement and reasoning.
- [Security best practices](https://modelcontextprotocol.io/docs/tutorials/security/security_best_practices): attacks and mitigations for implementers.
