---
day: 9
order: 1
title: Diameter of Binary Tree
pattern: Tree DFS
difficulty: Easy
leetcode: https://leetcode.com/problems/diameter-of-binary-tree/
solution: solutions/day-09-diameter-of-binary-tree.cpp
time: O(n)
space: O(h)
summary: One post-order pass. Each node returns its height to the parent and, on the side, records the longest path that bends at that node.
tags: ["Tree DFS", "Binary tree"]
practice:
  - title: "Binary Tree Maximum Path Sum"
    url: https://leetcode.com/problems/binary-tree-maximum-path-sum/
    difficulty: Hard
    tags: ["Tree DFS", "Dynamic programming"]
    twist: "Same return-one-thing, record-another shape, but drop a child branch when its sum is negative."
  - title: "Longest Univalue Path"
    url: https://leetcode.com/problems/longest-univalue-path/
    difficulty: Medium
    tags: ["Tree DFS"]
    twist: "A child's arm only counts if its value matches yours. Reset it to 0 otherwise."
  - title: "Diameter of N-Ary Tree"
    url: https://leetcode.com/problems/diameter-of-n-ary-tree/
    difficulty: Medium
    tags: ["Tree DFS"]
    twist: "Keep the two tallest child heights as you scan the children. Premium on LeetCode."
---

## The problem in one line

Find the length, **in edges**, of the longest path between any two nodes. It does not have to pass through the root.

## Spot the pattern

> **Signal:** "longest or best **path** in a tree" → **DFS that returns one value to the parent and updates a global best with another**.

## Brute force first

For every node, compute both subtree heights from scratch and add them. That's O(n²) on a skewed tree.

## The key insight

Every path has a highest node where it bends. At that node its length is `height(left) + height(right)`, counting heights in nodes.

- **Return** to the parent: `1 + max(left, right)`, because a path going upward can use only one side.
- **Record** on the side: `left + right`, the best path bending here.

## Walkthrough

```mermaid
flowchart TD
  1((1)) --> 2((2))
  1 --> 3((3))
  2 --> 4((4))
  2 --> 5((5))
```

| node | left h | right h | bend length | returns |
|---|---|---|---|---|
| 4 | 0 | 0 | 0 | 1 |
| 5 | 0 | 0 | 0 | 1 |
| 2 | 1 | 1 | 2 | 2 |
| 3 | 0 | 0 | 0 | 1 |
| 1 | 2 | 1 | **3** | 3 |

## C++ solution

@solution

## Why the code looks like this

- **Post-order:** a node needs both children's answers first.
- **`best` by reference**, so no member variable carries over between calls.
- **Edges versus nodes:** with heights counted in nodes, `left + right` is already the number of edges.

## Complexity

- **Time O(n):** each node once.
- **Space O(h)** recursion depth: O(log n) when balanced, O(n) for a chain.

## Optional: without recursion

*For the follow-up "the tree is a million nodes deep". Write the recursive version first.*

An explicit stack visits each node twice: once to push its children, and once to combine their heights.

```cpp
int diameterIterative(TreeNode* root) {
    int best = 0;
    unordered_map<TreeNode*, int> h{{nullptr, 0}};
    vector<pair<TreeNode*, bool>> st{{root, false}};
    while (!st.empty()) {
        auto [node, childrenDone] = st.back();
        st.pop_back();
        if (!node) continue;
        if (!childrenDone) {
            st.push_back({node, true});          // come back after the children
            st.push_back({node->left, false});
            st.push_back({node->right, false});
        } else {
            int l = h[node->left], r = h[node->right];
            best = max(best, l + r);
            h[node] = 1 + max(l, r);
        }
    }
    return best;
}
```

It moves the memory from the call stack to the heap, at O(n) space.

## Edge cases and traps

- Empty tree or single node → 0.
- Assuming the path goes through the root.
- Returning `left + right` to the parent, which would make the path fork.

## How to say it in the interview

> "Each path bends at one node, where its length is the sum of the two child heights. I do one post-order DFS that returns height upward and updates the best with that sum. O(n) time, O(height) space."

## Follow-ups to expect

- **Return the actual path?** Keep the deepest leaf for each side and rebuild from the best bend node.
- **Weighted edges?** Add weights to the heights, and clamp negative arms to 0.
- **A general graph that is a tree?** Two BFS passes: the farthest node from any start is one end of a diameter (with non-negative weights).
