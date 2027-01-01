---
day: 4
order: 2
title: Product of Array Except Self
pattern: Prefix sum
difficulty: Medium
leetcode: https://leetcode.com/problems/product-of-array-except-self/
solution: solutions/day-04-product-of-array-except-self.cpp
time: O(n)
space: O(1) extra
summary: Everything except i = (everything left of i) × (everything right of i). Two passes, no division.
tags: ["Prefix product", "Array"]
practice:
  - title: "Maximum Product Subarray"
    url: https://leetcode.com/problems/maximum-product-subarray/
    difficulty: Medium
    tags: ["Dynamic programming", "Array"]
    twist: "Track both the max and the min product ending here, because a negative number swaps them."
  - title: "Candy"
    url: https://leetcode.com/problems/candy/
    difficulty: Hard
    tags: ["Greedy", "Two-pass", "Array"]
    twist: "A left-to-right pass, then a right-to-left pass, taking the max. Same shape as prefix and suffix."
  - title: "Range Sum Query 2D - Immutable"
    url: https://leetcode.com/problems/range-sum-query-2d-immutable/
    difficulty: Medium
    tags: ["Prefix sum", "Matrix", "Design"]
    twist: "2D prefix sums with inclusion–exclusion. Get the off-by-one padding right."
---

## The problem in one line

Return an array where `answer[i]` is the product of every element except `nums[i]`, in O(n) time and **without using division**.

## Spot the pattern

> **Signal:** "for each index, combine everything **except** this one", or "everything to the left × everything to the right" → **prefix and suffix accumulations**.

It's the prefix-sum idea with multiplication instead of addition.

## Brute force first

For each `i`, multiply the other n − 1 values: O(n²).

The "obvious" trick, total product ÷ `nums[i]`, is banned. It also breaks on zeros: one zero makes the total 0, and dividing by zero is undefined. Interviewers ban division precisely to see if you find the prefix/suffix idea.

## The key insight

`answer[i] = (nums[0] × … × nums[i−1]) × (nums[i+1] × … × nums[n−1])`
           `= prefixProduct(i) × suffixProduct(i)`

Build the left products in one forward pass, **directly into `answer`**. Then sweep backwards with a single running variable `right`, multiplying it in. No extra arrays are needed, so the extra space is O(1) (the output array doesn't count, by the problem's rules).

## Walkthrough

`nums = [1, 2, 3, 4]`

| i | left product (pass 1) | right product (pass 2) | answer[i] |
|---|---|---|---|
| 0 | 1 | 2·3·4 = 24 | **24** |
| 1 | 1 | 3·4 = 12 | **12** |
| 2 | 1·2 = 2 | 4 | **8** |
| 3 | 1·2·3 = 6 | 1 | **6** |

```mermaid
flowchart TB
  subgraph p1["Pass 1: left to right"]
    direction LR
    a0["ans[0]=1"] --> a1["ans[1]=1"] --> a2["ans[2]=2"] --> a3["ans[3]=6"]
  end
  subgraph p2["Pass 2: right to left"]
    direction LR
    b3["ans[3]*=1"] --> b2["ans[2]*=4"] --> b1["ans[1]*=12"] --> b0["ans[0]*=24"]
  end
  p1 --> p2
```

## C++ solution

@solution

## Why the code looks like this

- **Write `answer[i] = left` before `left *= nums[i]`**, because the product must *exclude* index i. Swapping those two lines is the classic bug.
- **Zeros need no special case.** One zero: every answer is 0 except at the zero's own index. Two zeros: all answers are 0. The prefix/suffix math gives this for free.
- **`int` is safe**: the problem guarantees every prefix and suffix product fits in 32 bits.

## Complexity

- **Time O(n):** two passes.
- **Space O(1) extra:** only `left` and `right` besides the output array.

## Optional: one loop instead of two

*Not needed for the interview. Write the two-pass version above; this is for the "can you do it in one loop?" follow-up.*

Do you always need two loops? Conceptually yes: every index needs information from **both** sides, so something has to sweep forward and something has to sweep backward. But the two sweeps can run **at the same time** in one loop: `i` walks in from the left, `j = n − 1 − i` walks in from the right.

```cpp
vector<int> productExceptSelf(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n, 1);
    int left = 1, right = 1;
    for (int i = 0; i < n; i++) {
        int j = n - 1 - i;
        ans[i] *= left;   left  *= nums[i];   // left sweep
        ans[j] *= right;  right *= nums[j];   // right sweep
    }
    return ans;
}
```

- **Why it works:** `ans` starts as all 1s, and every index gets multiplied exactly twice, once by its left product (when `i` reaches it) and once by its right product (when `j` reaches it). Multiplication is order-independent, so it doesn't matter which comes first.
- **Same rule as before:** use the running value first, then update it, in both halves of the loop.
- **Same complexity:** O(n) time, O(1) extra space. It does exactly the same number of multiplications as two loops, so it isn't faster.
- **The stepping stone:** before the O(1) version, the most natural version has separate `startProduct[]` and `endProduct[]` arrays (O(n) extra space). It's a fine first answer to say out loud before optimizing.

> **What to say:** "This can be folded into one loop with two pointers, but it's the same O(n) work and the two-pass version is clearer, so I'd keep that."

## Edge cases and traps

- Two elements `[a, b]` → `[b, a]`.
- Negative numbers work unchanged.
- If an interviewer allows extra space, the version with separate `L[]` and `R[]` arrays is easier to explain first. Then optimize to the version above.

## How to say it in the interview

> "Every answer is the product to the left times the product to the right. I fill the left products into the output in a forward pass, then sweep back with a running right product. That's O(n) time, O(1) extra space, no division, and zeros are handled naturally."

## Follow-ups to expect

- **Why no division?** Zeros, and on real hardware, division is slower and loses precision with floating point.
- **Range product queries on a static array?** Prefix products, but zeros need a separate prefix count of zeros.
- **Trapping Rain Water** uses the same left-max and right-max two-pass shape.
