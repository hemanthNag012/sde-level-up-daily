---
day: 3
order: 2
title: Minimum Window Substring
pattern: Sliding window
difficulty: Hard
leetcode: https://leetcode.com/problems/minimum-window-substring/
solution: solutions/day-03-minimum-window-substring.cpp
time: O(|s| + |t|)
space: O(1) (128-slot table)
summary: Expand right until the window covers t, then shrink left as far as it stays valid. The "missing" counter makes the validity check O(1).
tags: ["Sliding window", "Hash map", "String"]
practice:
  - title: "Permutation in String"
    url: https://leetcode.com/problems/permutation-in-string/
    difficulty: Medium
    tags: ["Sliding window", "Counting"]
    twist: "A fixed-size window of length |s1|, with the same need/missing ledger."
  - title: "Replace the Substring for Balanced String"
    url: https://leetcode.com/problems/replace-the-substring-for-balanced-string/
    difficulty: Medium
    tags: ["Sliding window", "Counting"]
    twist: "Find the shortest window where the counts outside it are all ≤ n/4. The condition is on what's outside the window."
  - title: "Shortest Subarray with Sum at Least K"
    url: https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/
    difficulty: Hard
    tags: ["Monotonic deque", "Prefix sum"]
    twist: "Negatives break the sliding window. Use prefix sums with a monotonic deque instead."
---

## The problem in one line

Given strings `s` and `t`, return the shortest substring of `s` that contains every character of `t` **including duplicates**, or `""` if none exists.

## Spot the pattern

> **Signal:** "**shortest** contiguous window that satisfies a coverage condition" → **expand-then-shrink sliding window**.

It's the mirror image of Day 3's other problem. There you shrink to *restore* validity and measure the longest window. Here you shrink *while still valid* and measure the shortest.

## Brute force first

All O(n²) substrings × O(|t|) check each = O(n² · m). Hopeless at n = 10⁵.

## The key insight

Two ideas make it O(n):

1. **A debt ledger.** `need[c]` = how many more copies of `c` the window still owes. Start with the counts of `t`. Adding `s[right]` does `need[c]--`. Removing `s[left]` does `need[c]++`. Values can go **negative**, which means surplus copies the window doesn't need.
2. **One number for validity.** `missing` = total characters still owed. It only changes when a *needed* copy enters or leaves:
   - On add: if `need[c] > 0` before decrementing, a real debt was paid → `missing--`.
   - On remove: if `need[c] > 0` *after* incrementing, we gave away a needed copy → `missing++`.

So "is this window valid?" is just `missing == 0`, an O(1) check instead of comparing 26/128 counts every time.

## The loop, visually

```mermaid
flowchart TD
  A["right++ : take s[right]"] --> B{"missing == 0 ?"}
  B -- no --> A
  B -- yes --> C["record window if shorter"]
  C --> D["drop s[left], left++"]
  D --> B
```

## Walkthrough

`s = "ADOBECODEBANC"`, `t = "ABC"` → answer `"BANC"`

| step | window | missing | note |
|---|---|---|---|
| right reaches C (idx 5) | `ADOBEC` | 0 | first valid window, length 6 |
| shrink: drop A | `DOBEC` | 1 | A was needed → invalid again |
| right reaches A (idx 10) | `DOBECODEBA` | 0 | valid again |
| shrink: drop D,O,B,E | `CODEBA` | 0 | the B dropped was surplus, so still valid |
| shrink: drop C | `ODEBA` | 1 | C needed → stop |
| right reaches C (idx 12) | `ODEBANC` | 0 | valid |
| shrink to | `BANC` | 0 | **length 4 = best** |

## C++ solution

@solution

## Why the code looks like this

- **Only `need[]`, no separate window-count array.** One table holds both "what t needs" and "what the window has" as a difference. Half the bookkeeping, fewer bugs.
- **Store `bestStart` and `bestLen`, not a substring.** Calling `substr` inside the loop would make it O(n²) in the worst case. Copy once at the end.
- **`INT_MAX` as "not found"**, so the final check is one comparison.

## Complexity

- **Time O(|s| + |t|):** `right` and `left` each move at most |s| times.
- **Space O(1):** a fixed 128-entry table.

## Edge cases and traps

- `t` longer than `s` → `""` immediately.
- Duplicates in `t` (`t = "AA"`) are handled, because `need['A']` starts at 2.
- Case matters: `'a'` and `'A'` are different characters.
- Off-by-one: the window length is `right - left + 1`, measured **before** moving `left`.

## How to say it in the interview

> "Expand right until the window covers t, then shrink left while it still covers t, recording the shortest. To check coverage in O(1), I keep a need-count per character plus a single `missing` counter that changes only when a needed character enters or leaves. Both pointers move forward only, so it's linear."

## Follow-ups to expect

- **Permutation in String / Find All Anagrams:** fixed-size window with the same ledger.
- **Huge `s` streamed from disk:** the same algorithm works on a stream, but you need to buffer from `left` onward.
