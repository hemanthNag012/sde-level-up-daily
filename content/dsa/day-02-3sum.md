---
day: 2
order: 1
title: 3Sum
pattern: Two pointers
difficulty: Medium
leetcode: https://leetcode.com/problems/3sum/
solution: solutions/day-02-3sum.cpp
time: O(n²)
space: O(1) extra (besides sorting)
summary: Sort, fix one number, then solve Two Sum on the sorted rest with two pointers, skipping duplicates as you go.
tags: ["Two pointers", "Array", "Sorting"]
practice:
  - title: "3Sum Closest"
    url: https://leetcode.com/problems/3sum-closest/
    difficulty: Medium
    tags: ["Two pointers", "Sorting"]
    twist: "Same loop, but you track the minimum distance to the target instead of exact matches."
  - title: "4Sum"
    url: https://leetcode.com/problems/4sum/
    difficulty: Medium
    tags: ["Two pointers", "Sorting"]
    twist: "One more fixed index with duplicate skipping at both levels, and the sum overflows int, so use long long."
  - title: "3Sum With Multiplicity"
    url: https://leetcode.com/problems/3sum-with-multiplicity/
    difficulty: Medium
    tags: ["Two pointers", "Hash map", "Counting"]
    twist: "Count triplets instead of listing them: handle equal values with combinations, and answer modulo 10⁹+7."
---

## The problem in one line

Find all **unique** triplets in an array that sum to zero. Triplets must use three different positions, and the output may not contain the same triplet twice.

## Spot the pattern

> **Signal:** "pairs/triplets with a target sum", "unique combinations", order of output doesn't matter → **sort first, then two pointers**.

Sorting buys you two things: pointers can move in a direction that's guaranteed to raise or lower the sum, and duplicates sit next to each other so they're trivial to skip.

## Brute force first

Three nested loops, O(n³), plus a `set` to remove duplicate triplets. Correct but far too slow at n = 3000 (≈4.5 billion checks).

A better middle step: fix `i`, then run the **hash-map Two Sum from Day 1** on the rest → O(n²) time. It works, but deduplication gets fiddly. Sorting + two pointers is cleaner.

## The key insight

After sorting, fix the first number `nums[i]`. Now you need `nums[lo] + nums[hi] = -nums[i]` in the sorted range to its right, which is **Two Sum on a sorted array**:

- Sum too small → `lo++` (the only way to increase it).
- Sum too big → `hi--` (the only way to decrease it).
- Equal → record it, move both, skip duplicates.

**Why this never misses an answer:** if the sum is too small with `nums[lo]`, then `nums[lo]` can't pair with *any* index ≤ `hi` (they're all ≤ `nums[hi]`), so discarding it is safe. The same argument mirrored applies to `hi`.

**Deduplication, the part people get wrong:**
1. Skip `i` if `nums[i] == nums[i-1]`, because the same first number gives the same triplets.
2. After a match, advance `lo` past equal values (and `hi` too).

**Early exit:** once `nums[i] > 0`, everything to its right is also positive, so no zero sum remains.

## Walkthrough

Sorted: `[-4, -1, -1, 0, 1, 2]`

| i (value) | lo | hi | sum | action |
|---|---|---|---|---|
| 0 (−4) | −1 | 2 | −3 | too small → lo++ … no match for −4 |
| 1 (−1) | −1 (idx 2) | 2 | 0 | **record [−1, −1, 2]**, move both |
| 1 (−1) | 0 | 1 | 0 | **record [−1, 0, 1]**, move both → done |
| 2 (−1) | — | — | — | same as previous i → **skip** |
| 3 (0) | 1 | 2 | 3 | too big → hi--, pointers meet |

## C++ solution

@solution

## Why the code looks like this

- **`i < n - 2`** leaves room for `lo` and `hi`. With `n` signed, this is safe when n < 2 (the loop just doesn't run). That's why `n` is an `int` and not `size_t`; `size_t` minus 2 would wrap around to a huge number.
- **Skips happen after `++lo; --hi;`** and compare against the value just left behind (`nums[lo - 1]`, `nums[hi + 1]`).
- No `set<vector<int>>`: duplicates are prevented structurally, which keeps it O(n²) with O(1) extra space.

## Complexity

- **Time O(n²):** O(n log n) sort + n iterations × O(n) pointer sweep.
- **Space O(1) extra** besides the output (the sort is in place; `std::sort` uses O(log n) stack).
- O(n²) is optimal in the comparison model for this problem (it's the famous "3SUM conjecture"), which is a nice thing to mention.

## Edge cases and traps

- All zeros `[0, 0, 0, 0]` → exactly one triplet `[0, 0, 0]`.
- Fewer than 3 elements → empty result.
- Forgetting the `i` skip → duplicate triplets. Forgetting the `lo` skip → duplicates on inputs like `[-2, 0, 0, 2, 2]`.

## How to say it in the interview

> "I'll sort, fix the first element, and run two-pointer Two Sum on the remainder. Sorting lets me move pointers monotonically and puts duplicates next to each other, so I skip them in place instead of using a set. That's O(n²) time and O(1) extra space."

## Follow-ups to expect

- **3Sum Closest:** same loop, but track `abs(sum - target)` instead of exact matches.
- **4Sum / kSum:** recursion. Fix one element and reduce to (k−1)Sum, bottoming out at two pointers: O(n^(k−1)).
- **Count triplets with sum < target:** when `sum < target`, all `hi - lo` pairs count at once.
