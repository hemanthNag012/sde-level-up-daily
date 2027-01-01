---
day: 8
order: 1
title: Reorder List
pattern: Linked list
difficulty: Medium
leetcode: https://leetcode.com/problems/reorder-list/
solution: solutions/day-08-reorder-list.cpp
time: O(n)
space: O(1)
summary: Three classic moves in a row. Find the middle, reverse the second half, then weave the two halves together.
tags: ["Linked list", "Two pointers"]
practice:
  - title: "Palindrome Linked List"
    url: https://leetcode.com/problems/palindrome-linked-list/
    difficulty: Easy
    tags: ["Linked list", "Two pointers"]
    twist: "Same middle-and-reverse moves, then compare. Do it in O(1) space and restore the list afterwards."
  - title: "Reverse Nodes in k-Group"
    url: https://leetcode.com/problems/reverse-nodes-in-k-group/
    difficulty: Hard
    tags: ["Linked list", "Recursion"]
    twist: "Check that k nodes remain before reversing, and reconnect the previous group's tail to the new head."
  - title: "Sort List"
    url: https://leetcode.com/problems/sort-list/
    difficulty: Medium
    tags: ["Linked list", "Merge sort"]
    twist: "Merge sort on a list: find the middle, sort both halves, merge. Try the bottom-up version for O(1) space."
---

## The problem in one line

Rearrange `L0 → L1 → … → Ln` into `L0 → Ln → L1 → Ln−1 → …` by relinking nodes, without changing their values.

## Spot the pattern

> **Signal:** a linked list where you need to reach nodes **from the back**, but can only walk forward → **find the middle + reverse the second half**.

## Brute force first

Repeatedly walk to the tail, detach it and insert it after the current front node: O(n²).

## The key insight

The result alternates between the front of the first half and the front of the **reversed** second half. So:

```mermaid
flowchart TD
  A["1 → 2 → 3 → 4 → 5"] -->|"find middle"| B["1 → 2 → 3  and  4 → 5"]
  B -->|"reverse second"| C["1 → 2 → 3  and  5 → 4"]
  C -->|"weave"| D["1 → 5 → 2 → 4 → 3"]
```

Each move is a small problem you can practise on its own.

## Walkthrough

`1 → 2 → 3 → 4 → 5`, after cutting and reversing: `first = 1 → 2 → 3`, `prev = 5 → 4`

| step | link made | first | prev |
|---|---|---|---|
| 1 | 1 → 5 → 2 | 2 | 4 |
| 2 | 2 → 4 → 3 | 3 | null |

The loop stops when the second half is used up. `3` is already terminated.

## C++ solution

@solution

## Why the code looks like this

- **`while (fast->next && fast->next->next)`** leaves `slow` at the **end of the first half**, so the first half is equal to or one longer than the second.
- **`slow->next = nullptr`** is essential. Without the cut the weave creates a cycle.
- **Save `next` pointers before overwriting them**, both when reversing and when weaving.
- **Loop on `prev`**, the shorter half.

## Complexity

- **Time O(n):** three linear passes.
- **Space O(1):** pointers only.

## Optional: put the nodes in a vector

*Easier to write and a fair first answer, but it uses O(n) extra space.*

A vector of node pointers gives index access, so two pointers can walk in from both ends.

```cpp
void reorderListWithArray(ListNode* head) {
    vector<ListNode*> nodes;
    for (ListNode* p = head; p; p = p->next) nodes.push_back(p);
    if (nodes.empty()) return;
    int i = 0, j = nodes.size() - 1;
    while (i < j) {
        nodes[i]->next = nodes[j];
        if (++i == j) break;
        nodes[j]->next = nodes[i];
        --j;
    }
    nodes[i]->next = nullptr;
}
```

## Edge cases and traps

- Empty, one node, two nodes: nothing changes.
- Odd length: the middle node ends up last.
- Forgetting the final null terminator, which makes a cycle.

## How to say it in the interview

> "The output takes alternately from the front and the back. Since I can't walk backwards, I find the middle with slow and fast pointers, cut there, reverse the second half and merge the two alternately. That's O(n) time and O(1) space."

## Follow-ups to expect

- **Can you restore the original order?** Unweave, reverse the second half again, reconnect.
- **Why not swap values?** The problem forbids it, and real nodes may hold large or shared data.
- **Recursive solution?** Possible, but it uses O(n) stack.
