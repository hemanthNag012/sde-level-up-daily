---
day: 6
order: 2
title: Largest Rectangle in Histogram
pattern: Monotonic stack
difficulty: Hard
leetcode: https://leetcode.com/problems/largest-rectangle-in-histogram/
solution: solutions/day-06-largest-rectangle-in-histogram.cpp
time: O(n)
space: O(n)
summary: Every best rectangle is limited by one bar. An increasing stack finds, for each bar, the first shorter bar on both sides in one pass.
tags: ["Monotonic stack", "Array"]
practice:
  - title: "Maximal Rectangle"
    url: https://leetcode.com/problems/maximal-rectangle/
    difficulty: Hard
    tags: ["Monotonic stack", "Matrix", "Dynamic programming"]
    twist: "Treat each row as the floor of a histogram of consecutive 1s, then run today's solution once per row."
  - title: "Trapping Rain Water"
    url: https://leetcode.com/problems/trapping-rain-water/
    difficulty: Hard
    tags: ["Monotonic stack", "Two pointers"]
    twist: "A decreasing stack: each pop fills one horizontal layer of water between two walls."
  - title: "Maximum Subarray Min-Product"
    url: https://leetcode.com/problems/maximum-subarray-min-product/
    difficulty: Medium
    tags: ["Monotonic stack", "Prefix sum"]
    twist: "Same boundaries, but multiply the bar by the range sum. Take the modulo only after finding the maximum."
---

## The problem in one line

Bars of width 1 and given heights stand side by side. Find the area of the largest rectangle that fits inside them.

## Spot the pattern

> **Signal:** "for each element, how far can it **extend left and right** before hitting something smaller?" → **monotonic stack** for the nearest smaller on both sides.

## Brute force first

For every pair `(l, r)`, take the minimum height in the range times the width. With a running minimum this is O(n²). At n = 10⁵ that is 10¹⁰ steps: too slow.

## The key insight

The largest rectangle has some bar that sets its height. So for each bar `i`, ask: what is the widest rectangle of height exactly `heights[i]`?

It stretches until the **first shorter bar on each side**: `area = h[i] × (right − left − 1)`.

A stack of increasing heights gives both boundaries at the moment a bar is popped:

- the bar that causes the pop is the first shorter one on the **right**,
- the bar underneath in the stack is the first shorter one on the **left**.

```mermaid
flowchart LR
  L["left: new top of stack<br/>first shorter bar"] --- P["popped bar<br/>sets the height"] --- R["i: current bar<br/>first shorter bar"]
```

## Walkthrough

`heights = [2, 1, 5, 6, 2, 3]`

| i | h | popped (height × width) | stack after (heights) | best |
|---|---|---|---|---|
| 0 | 2 | | 2 | 0 |
| 1 | 1 | 2×1 = 2 | 1 | 2 |
| 2 | 5 | | 1, 5 | 2 |
| 3 | 6 | | 1, 5, 6 | 2 |
| 4 | 2 | 6×1 = 6, 5×2 = **10** | 1, 2 | 10 |
| 5 | 3 | | 1, 2, 3 | 10 |
| 6 | 0 | 3×1 = 3, 2×4 = 8, 1×6 = 6 | 0 | **10** |

## C++ solution

@solution

## Why the code looks like this

- **Loop to `i == n` with height 0:** the sentinel pops everything, so there is no second clean-up loop to get wrong.
- **Width is `i - left - 1`**, not `i - popped`. The popped bar may extend left over taller bars that were removed earlier.
- **`>=` pops equal heights too.** The first of two equal bars gets a width that is too small, but the later one computes the full width, so the maximum is still right.
- **`int` is enough:** at most 10⁵ bars × height 10⁴ = 10⁹.

## Complexity

- **Time O(n):** each index is pushed and popped once.
- **Space O(n)** for the stack.

## Optional: two boundary arrays instead of one pass

*Write whichever you can get right. This version is longer but easier to explain, and it's a good first answer.*

Compute the first shorter bar on the left for every index, do the same from the right, then take the best area.

```cpp
int largestRectangleTwoArrays(const vector<int>& h) {
    int n = h.size(), best = 0;
    vector<int> left(n), right(n), st;
    for (int i = 0; i < n; ++i) {                 // first shorter bar on the left
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        left[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; --i) {            // first shorter bar on the right
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        right[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    for (int i = 0; i < n; ++i) best = max(best, h[i] * (right[i] - left[i] - 1));
    return best;
}
```

- Same O(n) time and space, with three passes instead of one.

## Edge cases and traps

- Strictly increasing bars: nothing pops until the sentinel.
- All equal bars: the answer is height × n.
- `[2, 1, 2]` → 3: the best rectangle runs across the short bar.
- Forgetting that an empty stack means `left = -1`.

## How to say it in the interview

> "Every maximal rectangle is limited by some bar, so I want the first shorter bar on each side of every bar. An increasing stack gives me both when I pop: the current index is the right boundary and the new top is the left. A zero-height sentinel flushes the stack. It's O(n) time and space."

## Follow-ups to expect

- **Maximal rectangle of 1s in a matrix:** build a histogram per row and reuse this.
- **Why is the total work linear with a loop inside a loop?** Each index can only be popped once.
- **Bars of different widths?** Keep prefix sums of widths and use them for the width.
