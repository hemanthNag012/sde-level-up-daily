---
day: 4
order: 1
title: Subarray Sum Equals K
pattern: Prefix sum
difficulty: Medium
leetcode: https://leetcode.com/problems/subarray-sum-equals-k/
solution: solutions/day-04-subarray-sum-equals-k.cpp
time: O(n)
space: O(n)
summary: A subarray sum is a difference of two prefix sums. Count how many earlier prefixes equal (current − k). It's Two Sum on prefixes.
tags: ["Prefix sum", "Hash map", "Array"]
practice:
  - title: "Continuous Subarray Sum"
    url: https://leetcode.com/problems/continuous-subarray-sum/
    difficulty: Medium
    tags: ["Prefix sum", "Hash map", "Math"]
    twist: "Store the first index of each prefix mod k. Length must be at least 2, so store and don't overwrite."
  - title: "Subarray Sums Divisible by K"
    url: https://leetcode.com/problems/subarray-sums-divisible-by-k/
    difficulty: Medium
    tags: ["Prefix sum", "Hash map", "Math"]
    twist: "Negative remainders: normalise with ((p % k) + k) % k."
  - title: "Count Number of Nice Subarrays"
    url: https://leetcode.com/problems/count-number-of-nice-subarrays/
    difficulty: Medium
    tags: ["Prefix sum", "Hash map", "Sliding window"]
    twist: "Map odd to 1 and even to 0 and it becomes Subarray Sum Equals K. It's also solvable with atMost."
---

## The problem in one line

Count the **contiguous** subarrays whose elements add up to exactly `k`. Values can be **negative**.

## Spot the pattern

> **Signal:** "sum of a subarray equals / is divisible by / balances to …", especially with **negative numbers** → **prefix sums + hash map**.

**Why not sliding window?** A window needs "growing it makes the sum go up, shrinking makes it go down". Negative numbers break that, so you can't decide which pointer to move. Prefix sums don't care about signs.

## Brute force first

Fix a start, extend the end while keeping a running sum: O(n²). It's correct, and a fine first sentence, but too slow for n = 2 × 10⁴ when the follow-up asks for better.

## The key insight

Let `P[i]` = sum of the first `i` elements, with `P[0] = 0`. Then:

`sum(j+1 … i) = P[i] − P[j]`

We want `P[i] − P[j] = k`, which means **`P[j] = P[i] − k`**.

So while sweeping, for each new prefix `P[i]`, the number of subarrays ending here with sum k = **how many earlier prefixes equal `P[i] − k`**. Keep a hash map of *prefix value → count*. This is Day 1's Two Sum again, applied to prefixes, and counting instead of finding.

**Why `countOf[0] = 1`?** It represents the empty prefix before index 0, so a subarray starting at index 0 (where `P[i] = k`) gets counted.

## Walkthrough

`nums = [1, 2, 3]`, `k = 3`

| i | x | prefix | prefix − k | countOf has it? | result | countOf after |
|---|---|---|---|---|---|---|
| start | | 0 | | | 0 | `{0:1}` |
| 0 | 1 | 1 | −2 | no | 0 | `{0:1, 1:1}` |
| 1 | 2 | 3 | 0 | **yes ×1** → `[1,2]` | 1 | `{0:1, 1:1, 3:1}` |
| 2 | 3 | 6 | 3 | **yes ×1** → `[3]` | **2** | `{…, 6:1}` |

```mermaid
flowchart LR
  P0["P=0"] --> P1["P=1"] --> P3["P=3"] --> P6["P=6"]
  P0 -. "3 - 0 = k" .-> P3
  P3 -. "6 - 3 = k" .-> P6
```

Every dotted arrow is a pair of prefixes that differ by k, which is one subarray.

## C++ solution

@solution

## Why the code looks like this

- **Look up before inserting the current prefix.** Otherwise, with `k = 0`, a prefix would match itself and count an empty subarray.
- **`long long prefix`**: with n = 2 × 10⁴ and |values| ≤ 1000 the sum fits in `int`, but `long long` costs nothing and removes the question.
- **`find` instead of `operator[]`** for the lookup, so missing keys aren't inserted. Same habit as Day 1.

## Complexity

- **Time O(n):** one pass with O(1) average map operations.
- **Space O(n):** up to n + 1 distinct prefix values.

## Edge cases and traps

- `k = 0` with zeros in the array, e.g. `[0, 0]` → 3 subarrays. Works because of the lookup-before-insert order.
- Negative values, e.g. `[1, -1, 1]`, `k = 1` → 3. The sliding window approach fails here and prefix sums don't.
- Counting can overflow `int` in theory (up to n²/2 subarrays). Within LeetCode limits it fits.

## How to say it in the interview

> "A subarray sum is the difference of two prefix sums, so I need the number of earlier prefixes equal to the current prefix minus k. I keep a hash map of prefix counts, seeded with 0 for the empty prefix. That's O(n) time and O(n) space, and it handles negatives, which a sliding window can't."

## Follow-ups to expect

- **Subarray Sums Divisible by K:** key the map by `((prefix % k) + k) % k`.
- **Contiguous Array (equal 0s and 1s):** treat 0 as −1 and find prefix pairs with difference 0. Store the *first index* instead of a count to get the longest.
- **Only positive numbers?** Then a sliding window works with O(1) space.
