---
day: 5
order: 1
title: Search in Rotated Sorted Array
pattern: Binary search
difficulty: Medium
leetcode: https://leetcode.com/problems/search-in-rotated-sorted-array/
solution: solutions/day-05-search-in-rotated-sorted-array.cpp
time: O(log n)
space: O(1)
summary: At every mid, at least one half is sorted. Check if the target lies in that half's range, and throw away the other half.
tags: ["Binary search", "Array"]
practice:
  - title: "Find Minimum in Rotated Sorted Array"
    url: https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
    difficulty: Medium
    tags: ["Binary search", "Array"]
    twist: "Compare nums[mid] with nums[hi], not nums[lo]. Explain why."
  - title: "Search in Rotated Sorted Array II"
    url: https://leetcode.com/problems/search-in-rotated-sorted-array-ii/
    difficulty: Medium
    tags: ["Binary search", "Array"]
    twist: "With duplicates you can't tell which half is sorted when the ends equal mid. Shrink both ends."
  - title: "Find Peak Element"
    url: https://leetcode.com/problems/find-peak-element/
    difficulty: Medium
    tags: ["Binary search", "Array"]
    twist: "Not sorted at all: move toward the rising neighbour, because a peak must exist on that side."
---

## The problem in one line

A sorted array of **distinct** values was rotated at an unknown pivot (e.g. `[0,1,2,4,5,6,7]` → `[4,5,6,7,0,1,2]`). Find the target's index in **O(log n)**, or return −1.

## Spot the pattern

> **Signal:** "sorted (or *almost* sorted) array" + "O(log n) required" → **binary search**. The question is what rule lets you discard half each time.

Binary search doesn't need the whole array to be sorted. It needs **a test at `mid` that tells you which half can't contain the answer**.

## Brute force first

A linear scan is O(n). Correct, but the problem explicitly demands O(log n).

Another valid approach: binary search for the **pivot** (the smallest element) first, then a normal binary search in the correct half. That's two searches, still O(log n). The one-pass version below is shorter.

## The key insight

Cut a rotated sorted array anywhere and **at least one of the two halves is fully sorted**.

- If `nums[lo] <= nums[mid]`, the **left half `[lo..mid]` is sorted**.
  - If `nums[lo] <= target < nums[mid]`, the target is in it → `hi = mid − 1`.
  - Otherwise → `lo = mid + 1`.
- Else, the **right half `[mid..hi]` is sorted**.
  - If `nums[mid] < target <= nums[hi]` → `lo = mid + 1`.
  - Otherwise → `hi = mid − 1`.

You can only trust a range check on a **sorted** half, so always decide using the sorted one.

## Walkthrough

`nums = [4, 5, 6, 7, 0, 1, 2]`, `target = 0`

| lo | hi | mid (val) | sorted half | target in it? | next |
|---|---|---|---|---|---|
| 0 | 6 | 3 (7) | left `[4..7]` | no (0 < 4) | lo = 4 |
| 4 | 6 | 5 (1) | left `[0..1]` | yes (0 ≤ 0 < 1) | hi = 4 |
| 4 | 4 | 4 (0) | | **found** | return 4 |

```mermaid
flowchart TD
  A["mid = lo + (hi - lo) / 2"] --> F{"nums[mid] == target?"}
  F -- yes --> R["return mid"]
  F -- no --> B{"nums[lo] <= nums[mid]?"}
  B -- "yes: left sorted" --> C{"nums[lo] <= target < nums[mid]?"}
  C -- yes --> L1["hi = mid - 1"]
  C -- no --> R1["lo = mid + 1"]
  B -- "no: right sorted" --> D{"nums[mid] < target <= nums[hi]?"}
  D -- yes --> R2["lo = mid + 1"]
  D -- no --> L2["hi = mid - 1"]
```

## C++ solution

@solution

## Why the code looks like this

- **`<=` in `nums[lo] <= nums[mid]`**: when `lo == mid` (two elements left), the "left half" is a single element and counts as sorted. Using `<` sends you down the wrong branch on inputs like `[3, 1]`, target 1.
- **`lo + (hi - lo) / 2`** avoids `int` overflow from `lo + hi`. It's harmless here, but it's the habit interviewers look for.
- **`while (lo <= hi)`** with `mid ± 1` updates: the "find exact element" template. Compare with Koko below, which uses the other template.

## Complexity

- **Time O(log n):** the range halves every iteration.
- **Space O(1).**

## Edge cases and traps

- Not rotated at all (rotation 0 or n): the "left half sorted" branch handles it like a normal binary search.
- A single element, or the target missing → −1.
- **Duplicates** (Search in Rotated Sorted Array II): when `nums[lo] == nums[mid] == nums[hi]` you can't tell which half is sorted. Shrink with `lo++, hi--`, which makes the worst case O(n).

## How to say it in the interview

> "In a rotated sorted array, one side of mid is always sorted. I find that side by comparing nums[lo] with nums[mid], check whether the target falls within that sorted range, and discard the other half. That's O(log n), one pass, constant space."

## Follow-ups to expect

- **Find Minimum in Rotated Sorted Array:** compare `nums[mid]` with `nums[hi]` and move toward the unsorted side.
- **With duplicates:** see above. Explain why the worst case degrades.
