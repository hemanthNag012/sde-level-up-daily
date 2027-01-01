---
day: 12
order: 1
title: Merge Intervals
pattern: Intervals
difficulty: Medium
leetcode: https://leetcode.com/problems/merge-intervals/
solution: solutions/day-12-merge-intervals.cpp
time: O(n log n)
space: O(n)
summary: Sort by start. Each interval then either extends the last merged block or begins a new one.
tags: ["Intervals", "Sorting", "Array"]
practice:
  - title: "Insert Interval"
    url: https://leetcode.com/problems/insert-interval/
    difficulty: Medium
    tags: ["Intervals", "Array"]
    twist: "Already sorted, so do it in O(n): copy those before, merge the overlapping ones, copy the rest."
  - title: "Interval List Intersections"
    url: https://leetcode.com/problems/interval-list-intersections/
    difficulty: Medium
    tags: ["Intervals", "Two pointers"]
    twist: "The overlap is [max of starts, min of ends]. Advance whichever interval ends first."
  - title: "Employee Free Time"
    url: https://leetcode.com/problems/employee-free-time/
    difficulty: Hard
    tags: ["Intervals", "Heap", "Sorting"]
    twist: "Merge everyone's busy time; the gaps are the answer. Premium on LeetCode."
---

## The problem in one line

Given intervals, combine every group that overlaps and return the disjoint result.

## Spot the pattern

> **Signal:** intervals, meetings, ranges, "overlap" → **sort by start** (or sometimes by end), then sweep once.

## Brute force first

Repeatedly find any overlapping pair and replace it with its union until none remain: O(n²) or worse.

## The key insight

After sorting by start, anything that overlaps the current block must come **next**. So you only compare with the last block:

```mermaid
flowchart TD
  N["next interval"] --> Q{"start ≤ last block's end?"}
  Q -->|yes| E["end = max(end, next end)"]
  Q -->|no| A["append as a new block"]
```

## Walkthrough

`[[8,10], [1,3], [2,6], [15,18]]` sorted → `[1,3] [2,6] [8,10] [15,18]`

| interval | merged after |
|---|---|
| [1,3] | [1,3] |
| [2,6] | [1,6] |
| [8,10] | [1,6] [8,10] |
| [15,18] | [1,6] [8,10] [15,18] |

## C++ solution

@solution

## Why the code looks like this

- **`sort` on `vector<int>`** compares lexicographically, which is by start then end.
- **`<=`** merges intervals that only touch, as the problem requires.
- **`max` of the ends** handles an interval contained inside the block.

## Complexity

- **Time O(n log n):** the sort dominates.
- **Space O(n)** for the output.

## Optional: sweep line

*The same idea generalizes to "how many overlap at once?".*

Add +1 at each start and −1 at each end, walk the points in order, and close a block when the open count returns to 0.

```cpp
vector<vector<int>> mergeBySweep(const vector<vector<int>>& intervals) {
    map<int, int> change;                           // point -> net intervals opening there
    for (const auto& iv : intervals) {
        change[iv[0]]++;
        change[iv[1]]--;
    }
    vector<vector<int>> merged;
    int open = 0, start = 0;
    bool inside = false;
    for (auto [point, delta] : change) {
        if (!inside) { start = point; inside = true; }
        open += delta;
        if (open == 0) { merged.push_back({start, point}); inside = false; }
    }
    return merged;
}
```

Summing the changes at the same point is what makes touching intervals merge.

## Edge cases and traps

- Touching intervals `[1,4] [4,5]`.
- Full containment `[1,10] [2,3]`.
- Unsorted input.
- Setting the end to the new end without `max`.

## How to say it in the interview

> "I sort by start. Then each interval either overlaps the last merged one, where I extend its end, or starts after it, where I append it. O(n log n) for the sort and one linear pass."

## Follow-ups to expect

- **Intervals arrive one at a time?** Keep them in a `map` keyed by start and merge neighbours on insert.
- **Minimum meeting rooms?** The sweep line: the answer is the largest open count.
- **Half-open intervals?** Use `<` so that touching ones stay separate.
