---
day: 11
order: 1
title: Kth Largest Element in an Array
pattern: Heap
difficulty: Medium
leetcode: https://leetcode.com/problems/kth-largest-element-in-an-array/
solution: solutions/day-11-kth-largest-element-in-an-array.cpp
time: O(n log k)
space: O(k)
summary: Keep a min-heap of the k largest values. Its top is the k-th largest.
tags: ["Heap", "Top-K", "Array"]
practice:
  - title: "Top K Frequent Elements"
    url: https://leetcode.com/problems/top-k-frequent-elements/
    difficulty: Medium
    tags: ["Heap", "Hash map", "Bucket sort"]
    twist: "Count first. Then a size-k heap, or buckets indexed by frequency for O(n)."
  - title: "K Closest Points to Origin"
    url: https://leetcode.com/problems/k-closest-points-to-origin/
    difficulty: Medium
    tags: ["Heap", "Quickselect"]
    twist: "Flip it: a max-heap for the k smallest. Compare squared distances, no square roots."
  - title: "Find Median from Data Stream"
    url: https://leetcode.com/problems/find-median-from-data-stream/
    difficulty: Hard
    tags: ["Heap", "Two heaps", "Design"]
    twist: "A max-heap for the lower half and a min-heap for the upper half, rebalanced after each insert."
---

## The problem in one line

Return the k-th largest value in an unsorted array, counting duplicates.

## Spot the pattern

> **Signal:** "**top k**", "k-th largest or smallest", "k closest", especially over a **stream** → **heap of size k**.

## Brute force first

Sort descending and take index `k − 1`: O(n log n). Say it first, then improve.

## The key insight

You only need to remember the k best values. A **min-heap** of size k puts the weakest of them on top, ready to be thrown out.

For "k largest" use a min-heap; for "k smallest" use a max-heap.

## Walkthrough

`nums = [3, 2, 1, 5, 6, 4]`, `k = 2`

| x | heap after (sorted view) |
|---|---|
| 3 | 3 |
| 2 | 2, 3 |
| 1 | 2, 3 |
| 5 | 3, 5 |
| 6 | 5, 6 |
| 4 | 5, 6 → answer **5** |

## C++ solution

@solution

## Why the code looks like this

- **`greater<int>`** turns `priority_queue`, a max-heap by default, into a min-heap.
- **Push then pop** is shorter than comparing with the top first, and just as correct.
- **Duplicates count separately**, so nothing is de-duplicated.

## Complexity

- **Time O(n log k).**
- **Space O(k).**

## Optional: quickselect, O(n) on average

*The usual follow-up: "can you beat O(n log k)?".*

Partition around a random pivot into bigger, equal and smaller, then continue only in the part that holds index `k − 1`.

```cpp
int kthLargestQuickselect(vector<int> nums, int k) {
    int lo = 0, hi = (int)nums.size() - 1;
    int target = k - 1;                               // index in descending order
    while (true) {
        int pivot = nums[lo + rand() % (hi - lo + 1)];
        int bigger = lo, i = lo, smaller = hi;
        while (i <= smaller) {                        // three-way partition
            if (nums[i] > pivot) swap(nums[i++], nums[bigger++]);
            else if (nums[i] < pivot) swap(nums[i], nums[smaller--]);
            else ++i;
        }
        if (target < bigger) hi = bigger - 1;
        else if (target > smaller) lo = smaller + 1;
        else return pivot;
    }
}
```

- **Average O(n)**, worst case O(n²), made unlikely by the random pivot.
- **Three-way partitioning** matters: with many equal values a two-way partition degrades badly.
- In real C++ code, `nth_element` does this job. Mention it, but be able to write the partition.

| | Heap | Quickselect |
|---|---|---|
| Time | O(n log k) | O(n) average |
| Works on a stream | Yes | No |
| Modifies the input | No | Yes (or a copy) |

## Edge cases and traps

- `k = 1` (maximum) and `k = n` (minimum).
- All values equal.
- Using a max-heap of everything, which costs O(n) memory.

## How to say it in the interview

> "Sorting is O(n log n). I only need the k largest, so I keep a min-heap of size k for O(n log k). If the whole array is in memory and I can reorder it, quickselect gives O(n) on average."

## Follow-ups to expect

- **Data arrives continuously?** The heap works unchanged.
- **Data doesn't fit in memory?** The heap needs only k items; across machines, take the top k from each and merge.
- **Values in a small range?** Counting sort in O(n + range).
