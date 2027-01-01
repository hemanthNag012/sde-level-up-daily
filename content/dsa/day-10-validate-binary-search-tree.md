---
day: 10
order: 2
title: Validate Binary Search Tree
pattern: BST
difficulty: Medium
leetcode: https://leetcode.com/problems/validate-binary-search-tree/
solution: solutions/day-10-validate-binary-search-tree.cpp
time: O(n)
space: O(h)
summary: Pass an allowed (low, high) range down the tree. Each step left tightens the upper bound and each step right tightens the lower bound.
tags: ["BST", "Tree DFS", "Binary tree"]
practice:
  - title: "Kth Smallest Element in a BST"
    url: https://leetcode.com/problems/kth-smallest-element-in-a-bst/
    difficulty: Medium
    tags: ["BST", "Inorder"]
    twist: "Stop the in-order walk at the k-th node. For frequent updates, store subtree sizes."
  - title: "Recover Binary Search Tree"
    url: https://leetcode.com/problems/recover-binary-search-tree/
    difficulty: Medium
    tags: ["BST", "Inorder"]
    twist: "Two nodes were swapped: find one or two drops in the in-order sequence."
  - title: "Maximum Sum BST in Binary Tree"
    url: https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/
    difficulty: Hard
    tags: ["BST", "Tree DFS", "Dynamic programming"]
    twist: "Post-order: return whether the subtree is a BST, its min, max and sum, all at once."
---

## The problem in one line

Decide whether a binary tree is a valid BST: everything on the left is **strictly smaller**, everything on the right is **strictly larger**, at every node.

## Spot the pattern

> **Signal:** a rule that involves **ancestors**, not just the parent → **pass constraints down** the recursion. For BSTs, also remember: **in-order traversal is sorted**.

## Brute force first

For each node, find the maximum of its left subtree and the minimum of its right: O(n²) on a skewed tree.

## The key insight

Checking only `left < node < right` is wrong:

```mermaid
flowchart TD
  5((5)) --> 4((4))
  5 --> 6((6))
  6 --> 3((3))
  6 --> 7((7))
```

Every parent-child pair is fine, but `3` is in the right subtree of `5`. Each node needs the whole **range** inherited from its ancestors.

## Walkthrough

For the tree above:

| node | allowed range | ok? |
|---|---|---|
| 5 | (−∞, ∞) | yes |
| 4 | (−∞, 5) | yes |
| 6 | (5, ∞) | yes |
| 3 | (5, 6) | **no** |

## C++ solution

@solution

## Why the code looks like this

- **`long long` bounds:** node values may be `INT_MIN` or `INT_MAX`, so `int` sentinels would reject valid trees.
- **`<=` and `>=`:** duplicates are invalid.
- **`&&` short-circuits**, so it stops at the first violation.

## Complexity

- **Time O(n).**
- **Space O(h)** recursion.

## Optional: in-order must strictly increase

*Equally common in interviews. Know both.*

Walk in-order with an explicit stack and compare each node with the previous one.

```cpp
bool isValidInorder(TreeNode* root) {
    vector<TreeNode*> st;
    TreeNode* node = root;
    TreeNode* prev = nullptr;
    while (node || !st.empty()) {
        while (node) { st.push_back(node); node = node->left; }
        node = st.back();
        st.pop_back();
        if (prev && node->val <= prev->val) return false;   // must strictly increase
        prev = node;
        node = node->right;
    }
    return true;
}
```

Keeping a previous **node** instead of a previous value avoids the sentinel problem altogether.

## Edge cases and traps

- The deep violation shown above.
- Duplicate values.
- `INT_MIN` and `INT_MAX` as node values.

## How to say it in the interview

> "A node must satisfy every ancestor, not just its parent, so I pass down an open interval. Going left sets the upper bound to the node's value, going right sets the lower bound. I use 64-bit bounds to handle extreme values. O(n) time."

## Follow-ups to expect

- **Duplicates allowed on one side?** Make that bound inclusive.
- **O(1) space?** Morris in-order traversal.
- **Iterative version?** The in-order stack above.
