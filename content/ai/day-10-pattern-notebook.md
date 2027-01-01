---
day: 10
title: "Pattern notebook: Days 8–10"
summary: Notebook entries for linked lists, tree DFS, and tree BFS and BST, with templates, traps and a decision table.
---

## Why write these now

Days 8–10 are about **pointer and recursion structure**, which is where code tends to fall apart under pressure. A memorized skeleton frees your attention for the logic.

## Linked list (Day 8)

- **Signal:** relink without extra memory, reach from the back, O(1) removal of a known item.
- **Core idea:** slow and fast pointers, reversal, and sentinel nodes.
- **Template (reverse):**

```cpp
ListNode* prev = nullptr;
while (head) {
    ListNode* next = head->next;
    head->next = prev;
    prev = head;
    head = next;
}
return prev;
```

- **Traps:** losing `next` before saving it; forgetting to cut a list, which makes a cycle.
- **Problems:** [Reorder List](../dsa/day-08-reorder-list.html), [LRU Cache](../dsa/day-08-lru-cache.html).

## Tree DFS (Day 9)

- **Signal:** height, path, ancestor, anything built from subtree answers.
- **Core idea:** decide what a call **returns** and what it **records**.
- **Template:**

```cpp
int dfs(TreeNode* node, int& best) {
    if (!node) return 0;
    int l = dfs(node->left, best);
    int r = dfs(node->right, best);
    best = max(best, l + r);        // record
    return 1 + max(l, r);           // return
}
```

- **Traps:** returning both branches upward; assuming the path uses the root.
- **Problems:** [Diameter of Binary Tree](../dsa/day-09-diameter-of-binary-tree.html), [Lowest Common Ancestor](../dsa/day-09-lowest-common-ancestor-of-a-binary-tree.html).

## Tree BFS and BST (Day 10)

- **Signal:** anything per level; BST ordering, ranges, k-th smallest.
- **Core idea:** read the queue size to isolate a level; in a BST, pass bounds down or walk in-order.
- **Template (level order):**

```cpp
while (!q.empty()) {
    for (int n = q.size(); n > 0; --n) {
        TreeNode* node = q.front();
        q.pop();
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }
}
```

- **Traps:** reading `q.size()` inside the loop condition; checking only parent against child in a BST; `int` sentinels.
- **Problems:** [Right Side View](../dsa/day-10-binary-tree-right-side-view.html), [Validate BST](../dsa/day-10-validate-binary-search-tree.html).

## Quick decision table

| If the problem says… | Try first |
|---|---|
| middle, cycle, n-th from end | Slow and fast pointers |
| O(1) get and reorder | Hash map + doubly linked list |
| height, diameter, path sum | Post-order DFS |
| two nodes meet | DFS that returns what it found |
| level, depth, minimum steps | BFS |
| sorted order in a tree | In-order traversal |

## Recall test

1. Why does LRU need a doubly linked list?
2. What is the difference between returned and recorded values in tree DFS?
3. Why is `left < node < right` not enough to validate a BST?
4. From design: why does at-least-once delivery need idempotent consumers?
5. From AI: who executes a tool call, the model or your code?

## Further reading

- [NeetCode 150](https://neetcode.io/practice/practice/neetcode150): more problems for each pattern.
- [Striver's A2Z DSA sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/): C++ walkthroughs of lists and trees.
