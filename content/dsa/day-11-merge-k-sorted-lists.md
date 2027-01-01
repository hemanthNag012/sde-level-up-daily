---
day: 11
order: 2
title: Merge K Sorted Lists
pattern: Heap
difficulty: Hard
leetcode: https://leetcode.com/problems/merge-k-sorted-lists/
solution: solutions/day-11-merge-k-sorted-lists.cpp
time: O(N log k)
space: O(k)
summary: The next node overall is always one of the k current heads. A min-heap of heads finds it in O(log k).
tags: ["Heap", "Linked list", "Merge"]
practice:
  - title: "Kth Smallest Element in a Sorted Matrix"
    url: https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/
    difficulty: Medium
    tags: ["Heap", "Binary search", "Matrix"]
    twist: "Rows are sorted lists: pop k times. Or binary search on the value and count in O(n) per step."
  - title: "Find K Pairs with Smallest Sums"
    url: https://leetcode.com/problems/find-k-pairs-with-smallest-sums/
    difficulty: Medium
    tags: ["Heap"]
    twist: "Treat each nums1[i] as a sorted list of sums, and only push the next index when one is popped."
  - title: "Smallest Range Covering Elements from K Lists"
    url: https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/
    difficulty: Hard
    tags: ["Heap", "Sliding window"]
    twist: "Keep one element per list in the heap and track the current maximum. Stop when a list runs out."
---

## The problem in one line

Merge `k` sorted linked lists, with `N` nodes in total, into one sorted list.

## Spot the pattern

> **Signal:** "**k sorted** sources", "next smallest across many streams" → **min-heap holding one item per source** (k-way merge).

## Brute force first

Collect all values, sort, rebuild: O(N log N). Or scan all k heads for each node: O(N · k).

## The key insight

Each list is sorted, so the smallest remaining node is always at the **head** of some list. A heap of heads finds it in O(log k) instead of O(k).

```mermaid
flowchart LR
  L1["list 1: 1 → 4 → 5"] --> H(("min-heap<br/>of heads"))
  L2["list 2: 1 → 3 → 4"] --> H
  L3["list 3: 2 → 6"] --> H
  H --> O["output"]
```

## Walkthrough

| pop | pushed | heap (values) | output |
|---|---|---|---|
| start | | 1, 1, 2 | |
| 1 (list 1) | 4 | 1, 2, 4 | 1 |
| 1 (list 2) | 3 | 2, 3, 4 | 1, 1 |
| 2 (list 3) | 6 | 3, 4, 6 | 1, 1, 2 |
| 3 (list 2) | 4 | 4, 4, 6 | 1, 1, 2, 3 |

## C++ solution

@solution

## Why the code looks like this

- **A comparator struct:** comparing raw pointers would order by address. `a->val > b->val` makes it a min-heap.
- **A dummy head** removes the special case for the first node.
- **Skip null heads** before pushing.
- **Reuse the nodes** rather than allocating new ones. The last node appended already ends in null, because it was the last of its list.

## Complexity

- **Time O(N log k).**
- **Space O(k)** for the heap.

## Optional: merge in pairs (divide and conquer)

*Same time complexity with O(1) extra space, and it reuses "merge two sorted lists".*

Merge list 0 with 1, 2 with 3, and so on, then repeat with double the step.

```cpp
ListNode* mergeTwo(ListNode* a, ListNode* b) {
    ListNode dummy;
    ListNode* tail = &dummy;
    while (a && b) {
        ListNode*& smaller = (b->val < a->val) ? b : a;
        tail->next = smaller;
        tail = smaller;
        smaller = smaller->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

ListNode* mergeKByPairs(vector<ListNode*> lists) {
    if (lists.empty()) return nullptr;
    for (size_t step = 1; step < lists.size(); step *= 2)
        for (size_t i = 0; i + step < lists.size(); i += 2 * step)
            lists[i] = mergeTwo(lists[i], lists[i + step]);
    return lists[0];
}
```

There are log k rounds, each touching N nodes. Merging one list at a time into the result would be O(N · k).

## Edge cases and traps

- No lists, or all lists empty.
- Some lists empty.
- Writing the comparator the wrong way round, which gives descending output.

## How to say it in the interview

> "Only the k heads can be next, so I keep them in a min-heap. I pop the smallest, append it, and push its successor. That's N pops of O(log k). An alternative is pairwise merging with the same time and no heap."

## Follow-ups to expect

- **Merging sorted files larger than memory?** The same k-way merge over buffered readers: external sort.
- **Streams that never end?** Emit as you go, and decide what to do when one stream stalls.
- **Can it be parallel?** The pairwise rounds can run on separate threads.
