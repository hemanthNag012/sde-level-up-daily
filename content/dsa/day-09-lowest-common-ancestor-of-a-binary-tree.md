---
day: 9
order: 2
title: Lowest Common Ancestor of a Binary Tree
pattern: Tree DFS
difficulty: Medium
leetcode: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
solution: solutions/day-09-lowest-common-ancestor-of-a-binary-tree.cpp
time: O(n)
space: O(h)
summary: Ask each subtree what it found. The first node that hears from both sides, or is itself one of the targets, is the answer.
tags: ["Tree DFS", "Binary tree"]
practice:
  - title: "Lowest Common Ancestor of a Binary Tree III"
    url: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-iii/
    difficulty: Medium
    tags: ["Binary tree", "Two pointers"]
    twist: "Nodes have parent pointers, so it becomes the intersection of two linked lists. Premium on LeetCode."
  - title: "Lowest Common Ancestor of Deepest Leaves"
    url: https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/
    difficulty: Medium
    tags: ["Tree DFS"]
    twist: "Return (depth, node). Equal depths on both sides mean this node is the answer."
  - title: "Step-By-Step Directions From a Binary Tree Node to Another"
    url: https://leetcode.com/problems/step-by-step-directions-from-a-binary-tree-node-to-another/
    difficulty: Medium
    tags: ["Tree DFS", "String"]
    twist: "Build both root paths, strip the common prefix (that is the LCA), and turn the first path into U's."
---

## The problem in one line

Given two nodes `p` and `q` in a binary tree, return the deepest node that has both of them in its subtree. A node counts as its own ancestor.

## Spot the pattern

> **Signal:** "where do two nodes **meet**", or an answer that depends on what each subtree contains → **post-order DFS that returns what it found**.

## Brute force first

Find the path from the root to `p` and to `q`, then take the last node the paths share. O(n) time with two extra path arrays. It is a perfectly good first answer.

## The key insight

Let the function return "the interesting node in this subtree, if any":

- If this node is `p` or `q`, return it. Anything below can't give a lower common ancestor.
- If both children return something, `p` and `q` are on different sides, so **this node** is the answer.
- If only one does, pass it up unchanged.

## Walkthrough

```mermaid
flowchart TD
  3((3)) --> 5((5))
  3 --> 1((1))
  5 --> 6((6))
  5 --> 2((2))
  2 --> 7((7))
  2 --> 4((4))
```

For `p = 6`, `q = 4`:

| node | left returns | right returns | returns |
|---|---|---|---|
| 6 | | | 6 (is p) |
| 4 | | | 4 (is q) |
| 2 | null (7) | 4 | 4 |
| 5 | 6 | 4 | **5** |
| 3 | 5 | null | 5 |

## C++ solution

@solution

## Why the code looks like this

- **One base case covers three situations:** empty subtree, found `p`, found `q`.
- **Compare pointers, not values.**
- **Returning early at `p`** is safe only because both nodes are guaranteed to exist. If `q` is under `p`, then `p` is the answer anyway.

## Complexity

- **Time O(n).**
- **Space O(h)** for recursion.

## Optional: parent map and ancestor set

*Useful when you're asked for an iterative version, or for many queries on one tree.*

Record each node's parent until both targets are seen. Put all of `p`'s ancestors in a set, then climb from `q` until you hit one.

```cpp
TreeNode* lcaWithParents(TreeNode* root, TreeNode* p, TreeNode* q) {
    unordered_map<TreeNode*, TreeNode*> parent{{root, nullptr}};
    vector<TreeNode*> st{root};
    while (!parent.count(p) || !parent.count(q)) {
        TreeNode* node = st.back();
        st.pop_back();
        for (TreeNode* child : {node->left, node->right})
            if (child) { parent[child] = node; st.push_back(child); }
    }
    unordered_set<TreeNode*> ancestors;
    for (; p; p = parent[p]) ancestors.insert(p);
    while (!ancestors.count(q)) q = parent[q];
    return q;
}
```

O(n) time and O(n) space.

## Edge cases and traps

- One target is the ancestor of the other.
- A target is the root.
- If a target might be missing, the short solution is wrong: search the whole tree and count how many you found.

## How to say it in the interview

> "Each call reports whether it saw p or q. If a node gets a hit from both sides, it's the split point. If it is p or q itself, I return it. Otherwise I pass up the one hit. It's a single O(n) traversal."

## Follow-ups to expect

- **What if it's a BST?** Walk down from the root: go left if both values are smaller, right if both are larger, otherwise stop. O(h).
- **Nodes might not exist?** Count matches during a full traversal.
- **Many queries?** Binary lifting: O(n log n) preprocessing, O(log n) per query.
