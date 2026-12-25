---
day: 1
order: 2
title: Group Anagrams
pattern: Arrays + hashing
difficulty: Medium
leetcode: https://leetcode.com/problems/group-anagrams/
solution: solutions/day-01-group-anagrams.cpp
time: O(n · k)
space: O(n · k)
summary: Give every word a "canonical key" that's identical for all its anagrams, then bucket by key.
tags: ["Hash map", "String", "Array"]
practice:
  - title: "Determine if Two Strings Are Close"
    url: https://leetcode.com/problems/determine-if-two-strings-are-close/
    difficulty: Medium
    tags: ["Hash map", "String", "Sorting"]
    twist: "The canonical key is two parts: the same set of letters, and the same multiset of frequencies."
  - title: "Find Duplicate File in System"
    url: https://leetcode.com/problems/find-duplicate-file-in-system/
    difficulty: Medium
    tags: ["Hash map", "String"]
    twist: "Parse the paths, key by file content, and keep only groups with more than one file."
  - title: "Find Duplicate Subtrees"
    url: https://leetcode.com/problems/find-duplicate-subtrees/
    difficulty: Medium
    tags: ["Hash map", "Binary tree", "DFS"]
    twist: "The canonical key is a serialization of each subtree, built bottom-up."
---

## The problem in one line

Given a list of lowercase strings, group together the ones that are anagrams of each other (same letters, same counts, any order).

## Spot the pattern

> **Signal:** "group things that are *equivalent* under some rule" → **design a key that's identical for equivalent items, then use a hash map from key to bucket**.

This "canonical form" trick is everywhere: grouping shifted strings, deduplicating rotated arrays, grouping points by slope. The whole problem is choosing the key.

## Brute force first

Compare every pair of words with an "is anagram?" check and union the matches: O(n² · k) for n words of length k. Too slow for n = 10⁴, and messy to write.

## The key insight: what makes a good key?

Two words are anagrams **exactly when their letter counts match**. So any representation of letter counts is a valid key. Two options:

| Key | Example for `"eat"` | Cost per word | Notes |
|---|---|---|---|
| Sorted string | `"aet"` | O(k log k) | Simplest to write. Great default in an interview. |
| Count signature | `"1#0#0#0#1#…#1#…"` | O(k + 26) | Linear. Better when words are long. |

This solution uses the **count signature**. The `#` separator matters: without it, counts `[1, 12]` and `[11, 2]` would both become `"112"` and collide.

## Walkthrough

`["eat", "tea", "tan", "ate", "nat", "bat"]`

```mermaid
flowchart LR
  eat --> K1["a1 e1 t1"]
  tea --> K1
  ate --> K1
  tan --> K2["a1 n1 t1"]
  nat --> K2
  bat --> K3["a1 b1 t1"]
  K1 --> G1["[eat, tea, ate]"]
  K2 --> G2["[tan, nat]"]
  K3 --> G3["[bat]"]
```

Each word maps to its key. Same key → same bucket. Output the buckets.

## C++ solution

@solution

## Why the code looks like this

- **`array<int, 26> count{}`**: fixed size and zero-initialized, on the stack. Faster than a `vector` or a `map<char,int>`.
- **`key.reserve(...)`**: avoids repeated reallocation while building the key.
- **`move(words)`** when building the result: moves each bucket's vector instead of copying all the strings again.
- If you prefer the **sorted key**, the whole loop body becomes `string key = s; sort(key.begin(), key.end()); groups[key].push_back(s);`. Say both and pick one.

## Complexity

With n words of max length k:

- **Count key:** O(n · k) time (plus O(26) per word for building the key), O(n · k) space for the stored words and keys.
- **Sorted key:** O(n · k log k) time.

## Edge cases and traps

- An empty string `""` is a valid word. Its key is all zeros, and it groups with other empty strings.
- If the input could include uppercase or Unicode, `c - 'a'` breaks. Ask about the character set, then use a 128/256-sized array or a sorted key.
- Output order doesn't matter. Don't waste time sorting it.

## How to say it in the interview

> "Anagrams have identical letter counts, so I'll map every word to a canonical key and bucket by key in a hash map. Sorting each word gives the key in O(k log k). A 26-count signature does it in O(k). With the separator, distinct count vectors never produce the same string."

## Follow-ups to expect

- **Very long strings, few distinct letters?** The count key wins clearly.
- **Stream of words?** Same map, updated as words arrive.
- **Custom hash instead of a string key?** You can hash the `array<int,26>` directly with a custom hasher. It's faster but more code, so mention it as an optimization.
