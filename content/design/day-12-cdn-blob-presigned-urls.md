---
day: 12
title: CDN, blob storage, presigned URLs
summary: How to store and serve large files without pushing bytes through your application servers, and how to keep private files private.
---

## The problem this solves

Images, videos and documents are large and numerous. Databases are a poor home for them, and streaming them through app servers wastes bandwidth and connections. Three pieces solve it: **object storage** holds the bytes, a **CDN** serves them close to users, and **presigned URLs** let clients talk to storage directly with limited permission.

## Object (blob) storage

A flat namespace of `bucket/key → bytes + metadata` over HTTP, such as S3, GCS or Azure Blob.

| Property | Meaning |
|---|---|
| Very durable | Copies spread across devices and zones |
| Practically unlimited | No capacity planning per disk |
| Cheap per GB | With colder, cheaper tiers for old data |
| Whole objects | You replace an object rather than edit it in place |

Keep **metadata in your database** (owner, size, type, status, key) and the **bytes in storage**.

## Presigned URLs

Your server signs a URL that grants one operation on one object for a short time. The client then uploads or downloads directly.

```mermaid
sequenceDiagram
  participant C as Client
  participant A as API
  participant S as Object storage
  participant Q as Queue
  C->>A: I want to upload photo.jpg
  A->>A: authenticate, authorize, choose key
  A-->>C: presigned PUT URL (5 min)
  C->>S: PUT bytes
  S--)Q: object created event
  Q--)A: scan, make thumbnails, mark ready
```

- **Anyone holding the URL can use it** until it expires, so keep lifetimes short.
- The server chooses the key. Never trust a client's file name as a path.
- Constrain type and size (a presigned POST policy can enforce a size range), and **verify after upload**.
- Keep the object "pending" until checks pass.
- For large files use **multipart upload**: parts go in parallel and only failed ones are retried.

## CDN

Edge servers cache content near users.

```mermaid
flowchart LR
  U["User"] --> E["Nearby edge"]
  E -->|hit| U
  E -->|miss| O[("Origin:<br/>object storage")]
```

- **Cache-Control** headers set how long to keep an object.
- **Versioned file names** (`app.3f9a.js`) allow very long TTLs and need no purge.
- **Purge** is for mistakes and deletions, and takes time to propagate.
- Use **range requests** for video seeking and resumable downloads.
- **Private content:** signed URLs or signed cookies checked at the edge, with direct access to the bucket blocked.

## Trade-offs

| Choice | Gain | Cost |
|---|---|---|
| Upload through the API | Full control, inline validation | Servers carry every byte |
| Presigned upload | Scales freely | Validation happens afterwards |
| Long CDN TTL | Fast, cheap | Stale until purged |
| Cold storage tier | Lower storage price | Retrieval fees and delay |

## How it shows up in system design

File sharing, photo feeds, video streaming (Day 22), report downloads, Pastebin (Day 7). Estimate **bandwidth and egress cost**, not only storage. Add lifecycle rules to expire temporary files and abandoned multipart uploads.

## How to say it in the interview

> "Files go to object storage and only metadata goes to the database. The API authorizes the user and returns a short-lived presigned URL, so the client uploads directly. A storage event triggers scanning and thumbnails before the file is visible. Reads come through a CDN with versioned names and long TTLs, and private files need signed URLs."

## Further reading

- [Sharing objects with presigned URLs](https://docs.aws.amazon.com/AmazonS3/latest/userguide/ShareObjectPreSignedURL.html): how signing and expiry work.
- [Multipart upload overview](https://docs.aws.amazon.com/AmazonS3/latest/userguide/mpuoverview.html): uploading large objects in parts.
- [What is a CDN?](https://www.cloudflare.com/learning/cdn/what-is-a-cdn/): Cloudflare's introduction to edge caching.
- [MDN: HTTP caching](https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/Caching): Cache-Control, validation and versioned URLs.
