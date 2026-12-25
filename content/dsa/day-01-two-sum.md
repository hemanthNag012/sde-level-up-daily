---
day: 1
order: 1
title: Two Sum
pattern: Arrays + hashing
difficulty: Easy
leetcode: https://leetcode.com/problems/two-sum/
solution: solutions/day-01-two-sum.cpp
time: O(n)
space: O(n)
summary: Trade memory for speed. A hash map turns "search the rest of the array" into one O(1) lookup.
tags: ["Hash map", "Array"]
practice:
  - title: "4Sum II"
    url: https://leetcode.com/problems/4sum-ii/
    difficulty: Medium
    tags: ["Hash map", "Counting"]
    twist: "Four arrays: hash the sums of the first two, then look up the negated sums of the other two. O(n²) instead of O(n⁴)."
  - title: "Longest Consecutive Sequence"
    url: https://leetcode.com/problems/longest-consecutive-sequence/
    difficulty: Medium
    tags: ["Hash set", "Array"]
    twist: "O(n) without sorting: only start counting at numbers whose predecessor isn't in the set."
  - title: "Count Number of Bad Pairs"
    url: https://leetcode.com/problems/count-number-of-bad-pairs/
    difficulty: Medium
    tags: ["Hash map", "Math", "Counting"]
    twist: "Rewrite the condition as nums[i] − i == nums[j] − j, then count good pairs and subtract from the total."
---

## The problem in one line

Given an array of integers and a target, return the indices of the two numbers that add up to the target. Exactly one answer exists, and you can't use the same element twice.

## Spot the pattern

> **Signal:** "find a pair", "have I seen X before?", order of the input doesn't matter for the answer → **hash map of what you've seen so far**.

Whenever a brute force does "for each element, scan everything else for a match", ask: *can I remember the elements I've already passed, so the scan becomes a lookup?*

## Brute force first

Check every pair `(i, j)` with two nested loops. It's correct, and in an interview you should **say it out loud in one sentence**, but it costs **O(n²)** time. With n = 10⁴ that's ~50 million pair checks.

Sorting + two pointers gets O(n log n), but sorting destroys the original indices, which the answer needs. You'd have to sort `(value, index)` pairs. Workable, but more code than the hash map.

## The key insight

For each `nums[i]`, the partner it needs is fixed: `need = target - nums[i]`.
So the question for every element is simply: **"have I already seen `need`?"**

A hash map from *value → index* answers that in O(1) on average. One pass:

1. Compute `need`.
2. If `need` is in the map, done: return `{map[need], i}`.
3. Otherwise store `nums[i] → i` and move on.

**Why check before inserting?** It stops an element from pairing with itself. With `[3, 2, 4]`, target 6, checking 3 against itself would wrongly return `{0, 0}`.

## Walkthrough

`nums = [2, 7, 11, 15]`, `target = 9`

| i | nums[i] | need = 9 − nums[i] | map before | Found? | map after |
|---|---|---|---|---|---|
| 0 | 2 | 7 | `{}` | no | `{2:0}` |
| 1 | 7 | 2 | `{2:0}` | **yes, index 0** | return `[0, 1]` |

```mermaid
flowchart LR
  A["read nums[i]"] --> B["need = target - nums[i]"]
  B --> C{"need in map?"}
  C -- yes --> D["return map[need], i"]
  C -- no --> E["map[nums[i]] = i"]
  E --> A
```

## C++ solution

@solution

## Why the code looks like this

- **`unordered_map<int,int>`**: average O(1) find and insert. A `map` (red-black tree) would also work but makes it O(n log n).
- **`seen.reserve(nums.size())`**: avoids rehashing as the map grows. A small, real speedup; worth mentioning as "I know how the container works".
- **`seen.find(need)` instead of `seen[need]`**: `operator[]` *inserts* a default value when the key is missing, which silently corrupts the map. This is a classic C++ trap that interviewers notice.
- **Duplicates like `[3, 3]`**: the first 3 is stored, and the second finds it. Because we check before inserting, this works without special cases.

## Complexity

- **Time O(n):** one pass, O(1) average work per element.
- **Space O(n):** the map can hold up to n − 1 entries.
- Worst case for a hash map is O(n) per operation (all keys collide), but that's not what interviewers expect you to design around. Mention it only if asked.

## Edge cases and traps

- Negative numbers and zero work as is (`target - nums[i]` is plain subtraction).
- Overflow: values are within ±10⁹ on LeetCode, so `target - nums[i]` fits in `int`. If the limits were larger, use `long long`.
- Returning values instead of indices is the most common wrong answer. Read the question.

## How to say it in the interview

> "Brute force is checking every pair, O(n²). The complement for each number is fixed, so I can store numbers I've passed in a hash map from value to index and check for the complement in O(1). That's one pass, O(n) time and O(n) space. I check before inserting so an element can't pair with itself."

## Follow-ups to expect

- **Input is sorted?** Two pointers from both ends, O(1) space. (That's Day 2's pattern.)
- **Return all pairs / count pairs?** Store counts in the map instead of a single index.
- **Data streams in?** Same map, but keep it updated as values arrive (the "Two Sum III: data structure design" variant).
