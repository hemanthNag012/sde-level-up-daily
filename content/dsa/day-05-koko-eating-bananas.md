---
day: 5
order: 2
title: Koko Eating Bananas
pattern: Binary search
difficulty: Medium
leetcode: https://leetcode.com/problems/koko-eating-bananas/
solution: solutions/day-05-koko-eating-bananas.cpp
time: O(n log M)
space: O(1)
summary: Don't search the array, search the answer. "Can she finish at speed k?" flips from no to yes exactly once, so binary search for the flip.
tags: ["Binary search", "Array"]
practice:
  - title: "Capacity To Ship Packages Within D Days"
    url: https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/
    difficulty: Medium
    tags: ["Binary search", "Greedy", "Array"]
    twist: "The range is [max(w), sum(w)], and the check is a greedy count of days."
  - title: "Minimum Number of Days to Make m Bouquets"
    url: https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/
    difficulty: Medium
    tags: ["Binary search", "Array"]
    twist: "Binary search on the day. The check counts runs of adjacent bloomed flowers. Return −1 early if m·k > n."
  - title: "Split Array Largest Sum"
    url: https://leetcode.com/problems/split-array-largest-sum/
    difficulty: Hard
    tags: ["Binary search", "Greedy", "Dynamic programming"]
    twist: "Minimise the maximum: search on the answer, and the check is greedy splitting. Compare with the DP solution."
---

## The problem in one line

There are piles of bananas and `h` hours. Each hour Koko picks one pile and eats up to `k` bananas from it. Find the **minimum integer speed `k`** that finishes all piles within `h` hours.

## Spot the pattern

> **Signal:** "find the **minimum / maximum value** such that a condition holds", where checking one candidate is easy and the condition is **monotonic** → **binary search on the answer**.

This is one of the most valuable patterns for FAANG interviews, because it's hidden. Nothing in the input is sorted. What's "sorted" is the **yes/no answer over all speeds**:

```
speed k:   1  2  3  4  5  6 ...  max(pile)
finishes?  F  F  F  T  T  T ...  T
```

Faster eating never takes more hours, so once it's T it stays T. Find the first T.

The same shape appears in: Capacity to Ship Packages Within D Days, Split Array Largest Sum, Minimum Days to Make Bouquets, Magnetic Force Between Balls, Aggressive Cows.

## Brute force first

Try `k = 1, 2, 3, …` until it works: O(n · M) where M = largest pile (up to 10⁹). Far too slow.

## The key insight

1. **The search space:** `k` is in `[1, max(piles)]`. Faster than the biggest pile is pointless, since every pile already takes one hour.
2. **The check:** hours at speed k = `Σ ceil(pile / k)`, in O(n).
3. **Binary search** for the smallest k where `hours(k) <= h`:
   - `mid` works → the answer is `mid` or smaller → `hi = mid` (keep `mid`!).
   - `mid` fails → the answer is bigger → `lo = mid + 1`.

## Walkthrough

`piles = [3, 6, 7, 11]`, `h = 8`

| lo | hi | mid | hours(mid) = Σ ceil(p/mid) | ≤ 8? | next |
|---|---|---|---|---|---|
| 1 | 11 | 6 | 1+1+2+2 = 6 | yes | hi = 6 |
| 1 | 6 | 3 | 1+2+3+4 = 10 | no | lo = 4 |
| 4 | 6 | 5 | 1+2+2+3 = 8 | yes | hi = 5 |
| 4 | 5 | 4 | 1+2+2+3 = 8 | yes | hi = 4 |
| 4 | 4 | | | | **return 4** |

## C++ solution

@solution

## Why the code looks like this

- **`while (lo < hi)` with `hi = mid`**: the "first true" template. The loop ends with `lo == hi` pointing at the answer. Mixing it up with the `lo <= hi` template (Day 5's other problem) causes infinite loops. Memorize both:

| Goal | Loop | On success | On failure | Answer |
|---|---|---|---|---|
| Find an exact element | `lo <= hi` | return mid | `lo = mid+1` / `hi = mid-1` | −1 if loop ends |
| Find the first true | `lo < hi` | `hi = mid` | `lo = mid + 1` | `lo` |

- **Integer ceiling `(p + k - 1) / k`**: avoids floating point. `std::ceil(p / k)` with ints would floor first, which is a bug.
- **`long long hours`**: with 10⁴ piles of 10⁹ bananas at speed 1, the total is 10¹³, which overflows `int`. This is the bug that fails hidden tests.
- **The function `hoursAt` is separate** so the binary search reads like the idea: in an interview, write the check function first.

## Complexity

- **Time O(n · log M):** log₂(10⁹) ≈ 30 checks, each O(n).
- **Space O(1).**

## Edge cases and traps

- `h == piles.size()` → she must finish each pile in one hour → answer is `max(piles)`.
- `h` very large → answer is 1.
- The overflow above.

## How to say it in the interview

> "The answer is a speed between 1 and the largest pile, and feasibility is monotonic: if speed k works, any faster speed works. So I binary search on k, and for each candidate I compute the hours needed with integer ceiling division in O(n). Overall O(n log M)."

## Follow-ups to expect

- **Capacity to Ship Packages:** same template, search range `[max(weights), sum(weights)]`.
- **Why is it monotonic?** `ceil(p / k)` never increases as k increases, so neither does the sum.
- **Can you narrow the range?** Lower bound `ceil(sum / h)` is valid and saves a few iterations.
