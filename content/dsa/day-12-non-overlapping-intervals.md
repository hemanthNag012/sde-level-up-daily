---
day: 12
order: 2
title: Non-overlapping Intervals
pattern: Greedy
difficulty: Medium
leetcode: https://leetcode.com/problems/non-overlapping-intervals/
solution: solutions/day-12-non-overlapping-intervals.cpp
time: O(n log n)
space: O(log n) for sorting
summary: Removing the fewest is keeping the most. Always keep the interval that ends earliest.
tags: ["Greedy", "Intervals", "Sorting"]
practice:
  - title: "Minimum Number of Arrows to Burst Balloons"
    url: https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/
    difficulty: Medium
    tags: ["Greedy", "Intervals"]
    twist: "Same sort by end, but touching balloons share an arrow, and comparing by subtraction can overflow."
  - title: "Meeting Rooms II"
    url: https://leetcode.com/problems/meeting-rooms-ii/
    difficulty: Medium
    tags: ["Intervals", "Heap", "Sweep line"]
    twist: "Sort by start and keep a min-heap of end times. Premium on LeetCode."
  - title: "Maximum Profit in Job Scheduling"
    url: https://leetcode.com/problems/maximum-profit-in-job-scheduling/
    difficulty: Hard
    tags: ["Dynamic programming", "Binary search", "Intervals"]
    twist: "With profits, greedy fails. Sort by end, and for each job binary search the last compatible one."
---

## The problem in one line

Find the minimum number of intervals to remove so that the rest don't overlap. Touching is not overlapping.

## Spot the pattern

> **Signal:** "**maximum number** of non-overlapping activities", or the minimum removals → **greedy by earliest end**.

## Brute force first

Try keeping or dropping each interval: O(2ⁿ). A DP over sorted intervals gives O(n²).

## The key insight

`removals = n − (most you can keep)`.

To keep the most, choose the interval that **finishes first**. It leaves at least as much room as any other choice (the exchange argument): swap any optimal solution's first interval for the earliest-ending one and it stays valid.

## Walkthrough

`[[1,2], [2,3], [3,4], [1,3]]` sorted by end → `[1,2] [2,3] [1,3] [3,4]`

| interval | lastEnd before | action | lastEnd after |
|---|---|---|---|
| [1,2] | −∞ | keep | 2 |
| [2,3] | 2 | keep | 3 |
| [1,3] | 3 | remove | 3 |
| [3,4] | 3 | keep | 4 |

Answer: **1**.

## C++ solution

@solution

## Why the code looks like this

- **A comparator on `a[1]`**, passed by `const` reference to avoid copying.
- **`>=`** because `[1,2]` and `[2,3]` don't overlap.
- **`INT_MIN`** so the first interval is always kept.

## Complexity

- **Time O(n log n).**
- **Space O(log n)** for the sort's stack.

## Optional: sort by start instead

*Useful if the intervals are already sorted by start.*

When two overlap, remove one and keep the one with the **smaller end**.

```cpp
int eraseByStart(vector<vector<int>> intervals) {
    if (intervals.empty()) return 0;
    sort(intervals.begin(), intervals.end());
    int removed = 0, lastEnd = intervals[0][1];
    for (size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] >= lastEnd) lastEnd = intervals[i][1];
        else {
            ++removed;
            lastEnd = min(lastEnd, intervals[i][1]);   // keep whichever ends sooner
        }
    }
    return removed;
}
```

## Edge cases and traps

- Identical intervals: all but one are removed.
- One long interval covering several short ones: drop the long one.
- Sorting by start and always keeping the first, which is wrong.

## How to say it in the interview

> "Minimising removals is maximising what I keep, which is activity selection. I sort by end time and keep each interval that starts at or after the last kept end. Choosing the earliest end is safe by an exchange argument. O(n log n)."

## Follow-ups to expect

- **Weighted intervals?** DP with binary search, since greedy no longer works.
- **Why not sort by length?** A short interval in the middle can block two others.
- **Which intervals were removed?** Record them in the `else` branch.
