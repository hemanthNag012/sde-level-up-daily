---
day: 6
order: 1
title: Daily Temperatures
pattern: Monotonic stack
difficulty: Medium
leetcode: https://leetcode.com/problems/daily-temperatures/
solution: solutions/day-06-daily-temperatures.cpp
time: O(n)
space: O(n)
summary: Keep a stack of days still waiting for a warmer one. Each new day answers all the colder days on top, so every index is pushed and popped once.
tags: ["Monotonic stack", "Array"]
practice:
  - title: "Next Greater Element II"
    url: https://leetcode.com/problems/next-greater-element-ii/
    difficulty: Medium
    tags: ["Monotonic stack", "Circular array"]
    twist: "The array is circular: loop over 2n indices and use i % n, pushing only during the first pass."
  - title: "Online Stock Span"
    url: https://leetcode.com/problems/online-stock-span/
    difficulty: Medium
    tags: ["Monotonic stack", "Design"]
    twist: "Prices arrive one at a time and you look backwards. Store (price, span) pairs and merge spans as you pop."
  - title: "Sum of Subarray Minimums"
    url: https://leetcode.com/problems/sum-of-subarray-minimums/
    difficulty: Medium
    tags: ["Monotonic stack", "Contribution counting"]
    twist: "Count for how many subarrays each element is the minimum. Use strict on one side and non-strict on the other so duplicates are counted once."
---

## The problem in one line

For each day, how many days must you wait until a **warmer** temperature? Answer 0 if it never comes.

## Spot the pattern

> **Signal:** "for each element, find the **next** (or previous) element that is **greater** (or smaller)" → **monotonic stack**.

The words to watch for: next greater, next warmer, first taller to the right, span, "until a bigger one appears".

## Brute force first

For each day, scan forward until a warmer day shows up: O(n²). On a falling sequence every scan runs to the end.

The waste: many days are all waiting for the same thing, and the brute force searches for it once per day.

## The key insight

Flip the question. Instead of asking "when does day `i` get warmer?", let each new day announce: **"which earlier days am I the answer for?"**

- Keep a stack of indices that don't have an answer yet.
- From bottom to top their temperatures never go up. If a day were warmer than the one below it, it would already have answered it.
- So a new temperature only needs to look at the top: pop while it's warmer, then push itself.

## Walkthrough

`temperatures = [73, 74, 75, 71, 69, 72]`

| i | temp | popped (answer = i − j) | stack after (temps) |
|---|---|---|---|
| 0 | 73 | | 73 |
| 1 | 74 | day 0 → 1 | 74 |
| 2 | 75 | day 1 → 1 | 75 |
| 3 | 71 | | 75, 71 |
| 4 | 69 | | 75, 71, 69 |
| 5 | 72 | day 4 → 1, day 3 → 2 | 75, 72 |

Days 2 and 5 are left in the stack, so in this shortened input they stay 0.

## C++ solution

@solution

## Why the code looks like this

- **The stack holds indices, not temperatures.** The answer is a distance, and the temperature is one lookup away.
- **`>` and not `>=`:** an equal temperature is not warmer, so equal days stay stacked.
- **`wait` starts at 0**, so days left on the stack need no clean-up pass.
- **`vector` as a stack:** `back`, `push_back` and `pop_back` are all you need.

## Complexity

- **Time O(n):** the inner `while` looks nested, but each index is pushed once and popped at most once, so there are at most 2n stack operations in total.
- **Space O(n):** a falling sequence keeps every index on the stack.

## Optional: O(1) extra space, right to left

*Not needed for the interview. Write the stack version above; this is for the "can you drop the stack?" follow-up.*

Walk from right to left and use the answers you've already computed as **shortcuts**. If day `j` isn't warmer than day `i`, then nothing before `j`'s next warmer day can be either, so jump straight there.

```cpp
vector<int> dailyTemperaturesJump(vector<int>& t) {
    int n = t.size(), hottest = INT_MIN;
    vector<int> wait(n, 0);
    for (int i = n - 1; i >= 0; --i) {
        if (t[i] >= hottest) { hottest = t[i]; continue; }   // nothing warmer ahead
        int j = i + 1;
        while (t[j] <= t[i]) j += wait[j];                   // skip to the next warmer day
        wait[i] = j - i;
    }
    return wait;
}
```

- **Why `hottest` matters:** without it, a day with no warmer day ahead would jump on a 0 and loop forever.
- **Complexity:** O(n) amortized time, O(1) extra space besides the output.

## Edge cases and traps

- Strictly falling temperatures → all zeros.
- All equal → all zeros, which catches the `>=` mistake.
- One day or an empty list.
- Writing the temperature difference instead of the index difference.

## How to say it in the interview

> "This is a next-greater-element problem. I keep a stack of indices that are still waiting, with temperatures non-increasing from bottom to top. Each new day pops every colder day and records the distance. Every index is pushed and popped at most once, so it's O(n) time and O(n) space."

## Follow-ups to expect

- **Next colder day?** Flip the comparison.
- **Previous warmer day?** Same loop, but read the answer from the top of the stack after popping.
- **Temperatures as a stream?** The stack works as is: answers are emitted as later days arrive.
