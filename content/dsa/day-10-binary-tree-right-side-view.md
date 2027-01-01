---
day: 10
order: 1
title: Binary Tree Right Side View
pattern: Tree BFS
difficulty: Medium
leetcode: https://leetcode.com/problems/binary-tree-right-side-view/
solution: solutions/day-10-binary-tree-right-side-view.cpp
time: O(n)
space: O(w), w = widest level
summary: Walk the tree level by level and keep the last node of each level.
tags: ["Tree BFS", "Binary tree", "Queue"]
practice:
  - title: "Binary Tree Zigzag Level Order Traversal"
    url: https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/
    difficulty: Medium
    tags: ["Tree BFS", "Queue"]
    twist: "Size the level array up front and fill it from either end, instead of reversing it afterwards."
  - title: "Maximum Width of Binary Tree"
    url: https://leetcode.com/problems/maximum-width-of-binary-tree/
    difficulty: Medium
    tags: ["Tree BFS", "Indexing"]
    twist: "Give nodes heap indices 2i and 2i+1, and subtract each level's first index to avoid overflow."
  - title: "Vertical Order Traversal of a Binary Tree"
    url: https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/
    difficulty: Hard
    tags: ["Tree BFS", "Sorting", "Hash map"]
    twist: "Group by column, then sort by row and then by value. The tie rule is where most solutions fail."
---

## The problem in one line

Standing to the right of a binary tree, list the values you can see from top to bottom.

## Spot the pattern

> **Signal:** "per **level**", "per depth", "first or last in each row", "minimum steps" → **BFS with a level-size loop**.

## Brute force first

Compute the height, then for each depth traverse the whole tree to find the rightmost node: O(n · h).

## The key insight

You see exactly one node per level: **the last one in left-to-right order**. BFS visits level by level, so reading the queue size before each level marks where it ends.

The trap answer is "just follow right children". It fails when the left subtree is deeper than the right.

## Walkthrough

```mermaid
flowchart TD
  1((1)) --> 2((2))
  1 --> 3((3))
  2 --> 4((4))
```

| level | queue at start | last → view |
|---|---|---|
| 0 | 1 | 1 |
| 1 | 2, 3 | 3 |
| 2 | 4 | 4 (a left child that shows) |

## C++ solution

@solution

## Why the code looks like this

- **`levelSize = q.size()` before the loop**, because the queue grows while you process the level.
- **Push left before right**, so the last popped node is the rightmost.
- **Early return for an empty tree**, so a null pointer never enters the queue.

## Complexity

- **Time O(n).**
- **Space O(w):** up to about n/2 for a full bottom level.

## Optional: DFS, right child first

*Shorter, and a good answer to "can you do it without a queue?".*

Visit root → right → left. The **first** node you reach at each depth is the visible one, and `view.size()` tells you whether that depth is already filled.

```cpp
void visit(TreeNode* node, size_t depth, vector<int>& view) {
    if (!node) return;
    if (depth == view.size()) view.push_back(node->val);   // first node seen at this depth
    visit(node->right, depth + 1, view);
    visit(node->left, depth + 1, view);
}
```

Call it with `visit(root, 0, view)`. Space is O(h) for recursion, which is better for wide trees and worse for deep ones.

## Edge cases and traps

- Empty tree → empty list.
- Left-only chain → every node is visible.
- A deeper left subtree showing below a shorter right one.

## How to say it in the interview

> "One visible node per level, the rightmost. I'll BFS level by level and record the last node of each. O(n) time, and space proportional to the widest level."

## Follow-ups to expect

- **Left side view?** Record the first node of each level.
- **Largest value or average per level?** Same loop, different aggregate.
- **DFS or BFS for a very wide tree?** DFS uses less memory.
