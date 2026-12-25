---
day: 2
order: 2
title: Container With Most Water
pattern: Two pointers
difficulty: Medium
leetcode: https://leetcode.com/problems/container-with-most-water/
solution: solutions/day-02-container-with-most-water.cpp
time: O(n)
space: O(1)
summary: Start with the widest container and always move the shorter wall, the only move that could ever find a bigger area.
tags: ["Two pointers", "Greedy", "Array"]
practice:
  - title: "Trapping Rain Water"
    url: https://leetcode.com/problems/trapping-rain-water/
    difficulty: Hard
    tags: ["Two pointers", "Prefix max", "Array"]
    twist: "Water above each bar is min(leftMax, rightMax) − height. Move the side with the smaller max."
  - title: "Boats to Save People"
    url: https://leetcode.com/problems/boats-to-save-people/
    difficulty: Medium
    tags: ["Two pointers", "Greedy", "Sorting"]
    twist: "Sort, then always try to pair the heaviest person with the lightest. Prove why that greedy is safe."
  - title: "Sort Colors"
    url: https://leetcode.com/problems/sort-colors/
    difficulty: Medium
    tags: ["Three pointers", "Array"]
    twist: "Dutch national flag: three pointers in one pass, and don't advance mid after swapping with high."
---

## The problem in one line

Given wall heights at positions 0…n−1, choose two walls that, with the x-axis, hold the most water. Area = `min(h[i], h[j]) × (j − i)`.

## Spot the pattern

> **Signal:** "pick two positions in an array to maximize something that depends on both the **distance** and a **min/max** of the values" → **two pointers from the ends, with a greedy rule for which pointer to move**.

## Brute force first

Try all pairs: O(n²). With n = 10⁵ that's 5 billion pairs, which won't pass.

## The key insight: why moving the shorter wall is safe

Start at `lo = 0`, `hi = n − 1`, the widest container. Suppose `h[lo] < h[hi]`.

Look at every container that uses `lo` with some wall `j` closer than `hi`:
- Its **width is smaller** (`j − lo < hi − lo`).
- Its **height is still capped by `h[lo]`** (the min can't exceed the shorter wall).

So every such container is **no bigger than the one we just measured**. `lo` has nothing better to offer, and we can discard it with `lo++`. The same argument applies to `hi` when it's the shorter one.

Each step permanently rules out one wall, so after n − 1 steps we've considered every wall that could matter.

## Walkthrough

`h = [1, 8, 6, 2, 5, 4, 8, 3, 7]`

| lo (h) | hi (h) | width | area | best | move |
|---|---|---|---|---|---|
| 0 (1) | 8 (7) | 8 | 8 | 8 | lo is shorter → lo++ |
| 1 (8) | 8 (7) | 7 | **49** | 49 | hi is shorter → hi-- |
| 1 (8) | 7 (3) | 6 | 18 | 49 | hi-- |
| 1 (8) | 6 (8) | 5 | 40 | 49 | equal → hi-- |
| … | … | … | ≤ 49 | 49 | … |

```mermaid
flowchart LR
  S["lo = 0, hi = n-1"] --> M["area = min(h[lo], h[hi]) * (hi - lo)"]
  M --> U["best = max(best, area)"]
  U --> Q{"h[lo] < h[hi]?"}
  Q -- yes --> L["lo++"]
  Q -- no --> R["hi--"]
  L --> C{"lo < hi?"}
  R --> C
  C -- yes --> M
  C -- no --> E["return best"]
```

## C++ solution

@solution

## Why the code looks like this

- **Equal heights:** moving either pointer is fine. With equal walls, any inner container using either one is capped by that same height with less width, so neither wall can do better.
- **`int` is enough:** heights ≤ 10⁴ and width ≤ 10⁵ give an area ≤ 10⁹, which fits in a 32-bit int. Say this out loud; it shows you checked.

## Complexity

- **Time O(n):** each iteration moves one pointer inward.
- **Space O(1).**

## Edge cases and traps

- Two walls → one container, the loop runs once.
- Don't confuse this with **Trapping Rain Water** (sum of water over all bars). Same two-pointer family, different invariant.
- Moving the taller wall "because it looks promising" breaks correctness. The proof above is the whole reason the greedy rule works.

## How to say it in the interview

> "Start with the widest pair. The area is limited by the shorter wall, and any container that keeps that wall but moves the other one inward is narrower and no taller, so the shorter wall can be discarded. Each step discards one wall: O(n) time, O(1) space."

## Follow-ups to expect

- **Trapping Rain Water:** two pointers with `leftMax`/`rightMax`.
- **Prove it:** use the argument above. Interviewers at Google and Meta often push for the proof on this one.
