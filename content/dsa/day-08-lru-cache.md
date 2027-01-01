---
day: 8
order: 2
title: LRU Cache
pattern: Linked list
difficulty: Medium
leetcode: https://leetcode.com/problems/lru-cache/
solution: solutions/day-08-lru-cache.cpp
time: O(1) average per call
space: O(capacity)
summary: A hash map finds the entry, a doubly linked list keeps recency order. Together, get and put are both O(1).
tags: ["Linked list", "Hash map", "Design"]
practice:
  - title: "LFU Cache"
    url: https://leetcode.com/problems/lfu-cache/
    difficulty: Hard
    tags: ["Design", "Hash map", "Linked list"]
    twist: "One recency list per frequency, plus a pointer to the minimum frequency. A new key always resets it to 1."
  - title: "Design Browser History"
    url: https://leetcode.com/problems/design-browser-history/
    difficulty: Medium
    tags: ["Design", "Linked list", "Array"]
    twist: "Visiting a page discards all forward history. Compare a linked list with an array plus two indices."
  - title: "All O`one Data Structure"
    url: https://leetcode.com/problems/all-oone-data-structure/
    difficulty: Hard
    tags: ["Design", "Hash map", "Linked list"]
    twist: "A linked list of count buckets, each holding a set of keys, so min and max are at the two ends."
---

## The problem in one line

Build a fixed-capacity key-value cache whose `get` and `put` run in O(1), evicting the **least recently used** key when full.

## Spot the pattern

> **Signal:** "O(1) lookup **and** O(1) reordering or eviction" → **hash map + doubly linked list**.

Neither structure does both alone: a map has no order, and a list has no fast lookup.

## Brute force first

Keep a vector of `(key, value)` ordered by recency. Lookup and move-to-front are both O(n).

## The key insight

Keep entries in a doubly linked list ordered by recency, and map each key to **its list node**. Removing a known node from a doubly linked list is O(1).

```mermaid
flowchart LR
  M["hash map<br/>key → node"] -.-> B
  H["front: newest"] --> A["(3,3)"] <--> B["(1,1)"] <--> T["back: evict next"]
```

## Walkthrough

capacity 2

| call | list (newest first) | returns |
|---|---|---|
| put(1,1) | 1 | |
| put(2,2) | 2, 1 | |
| get(1) | 1, 2 | 1 |
| put(3,3) | 3, 1 (evicts 2) | |
| get(2) | 3, 1 | −1 |

## C++ solution

@solution

## Why the code looks like this

- **`std::list::splice`** relinks a node without copying it, and its iterator stays valid, so the map never needs updating.
- **The list stores the key too.** On eviction you start from the node and must erase its map entry.
- **Update before the capacity check:** overwriting an existing key must not evict anything.
- **`get` counts as a use**, so it moves the node to the front.

## Complexity

- **Time O(1)** average per call (hash map).
- **Space O(capacity).**

## Optional: write the linked list yourself

*Interviewers sometimes ask you not to use `std::list`. Practise this version too.*

Two **sentinel** nodes at the ends remove every null check.

```cpp
class LRUCacheByHand {
    struct Node { int key, value; Node *prev, *next; };
    int capacity;
    Node head{0, 0, nullptr, nullptr}, tail{0, 0, nullptr, nullptr};   // sentinels
    unordered_map<int, Node*> where;

    void unlink(Node* n) { n->prev->next = n->next; n->next->prev = n->prev; }
    void pushFront(Node* n) {
        n->prev = &head; n->next = head.next;
        head.next->prev = n; head.next = n;
    }

public:
    LRUCacheByHand(int capacity) : capacity(capacity) { head.next = &tail; tail.prev = &head; }
    ~LRUCacheByHand() { for (auto& entry : where) delete entry.second; }
    LRUCacheByHand(const LRUCacheByHand&) = delete;
    LRUCacheByHand& operator=(const LRUCacheByHand&) = delete;

    int get(int key) {
        auto it = where.find(key);
        if (it == where.end()) return -1;
        unlink(it->second); pushFront(it->second);
        return it->second->value;
    }

    void put(int key, int value) {
        auto it = where.find(key);
        if (it != where.end()) {
            it->second->value = value;
            unlink(it->second); pushFront(it->second);
            return;
        }
        if (capacity <= 0) return;
        if ((int)where.size() == capacity) {
            Node* old = tail.prev;
            unlink(old); where.erase(old->key); delete old;
        }
        Node* n = new Node{key, value, nullptr, nullptr};
        pushFront(n); where[key] = n;
    }
};
```

## Edge cases and traps

- Capacity 1.
- `put` on an existing key when full.
- Forgetting to erase the evicted key from the map, which leaves a dangling pointer.

## How to say it in the interview

> "I need O(1) lookup and O(1) recency updates, so I'll combine a hash map with a doubly linked list. The map points to list nodes, every access moves the node to the front, and eviction removes from the back."

## Follow-ups to expect

- **Thread safety?** A mutex around both calls, since even `get` mutates the order. Shard by key to reduce contention.
- **Expiry (TTL)?** Store a timestamp and treat expired entries as misses.
- **Distributed version?** Partition keys with consistent hashing, each node running its own LRU.
