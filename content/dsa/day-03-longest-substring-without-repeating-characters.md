---
day: 3
order: 1
title: Longest Substring Without Repeating Characters
pattern: Sliding window
difficulty: Medium
leetcode: https://leetcode.com/problems/longest-substring-without-repeating-characters/
solution: solutions/day-03-longest-substring-without-repeating-characters.cpp
time: O(n)
space: O(1) (128-slot table)
summary: Keep a window with no repeats. When a repeat arrives, jump the left edge past the character's last position.
tags: ["Sliding window", "Hash map", "String"]
practice:
  - title: "Longest Repeating Character Replacement"
    url: https://leetcode.com/problems/longest-repeating-character-replacement/
    difficulty: Medium
    tags: ["Sliding window", "Counting"]
    twist: "The window is valid while length − maxFreq ≤ k. maxFreq never needs to decrease."
  - title: "Max Consecutive Ones III"
    url: https://leetcode.com/problems/max-consecutive-ones-iii/
    difficulty: Medium
    tags: ["Sliding window", "Array"]
    twist: "Rephrase it as the longest window with at most k zeros."
  - title: "Subarrays with K Different Integers"
    url: https://leetcode.com/problems/subarrays-with-k-different-integers/
    difficulty: Hard
    tags: ["Sliding window", "Hash map", "Counting"]
    twist: "Exactly k is hard to slide, so count atMost(k) − atMost(k − 1)."
---

## The problem in one line

Return the length of the longest **contiguous** substring that has no repeated characters.

## Spot the pattern

> **Signal:** "longest / shortest **contiguous** substring or subarray such that some condition holds", where the condition stays true when you shrink the window → **variable-size sliding window**.

Two pointers `left` and `right` bound the window. `right` always moves forward. `left` moves forward only when the window breaks the rule. Each index enters and leaves the window at most once → O(n).

## Brute force first

Check every substring for uniqueness: O(n²) substrings × O(n) check = O(n³), or O(n²) if you extend each start with a set. Too slow for n = 5 × 10⁴.

## The key insight

Maintain the invariant: **`s[left..right]` has no repeats**.

When `s[right]` was already seen *inside the current window*, the window must drop everything up to and including that earlier copy. Instead of shrinking one step at a time (the `set` version), store the **last index** of every character and **jump** `left` straight to `lastSeen[c] + 1`.

**The subtle part:** the condition is `lastSeen[c] >= left`, not just "seen before". A character seen *before* the window started is irrelevant. Without the check, `left` could move **backwards**. Try `"abba"`: at the final `a`, its last index 0 is left of the window, so `left` must stay at 2.

## Walkthrough

`s = "abcabcbb"`

| right | char | lastSeen[char] | left after | window | best |
|---|---|---|---|---|---|
| 0 | a | −1 | 0 | `a` | 1 |
| 1 | b | −1 | 0 | `ab` | 2 |
| 2 | c | −1 | 0 | `abc` | **3** |
| 3 | a | 0 (≥ left) | 1 | `bca` | 3 |
| 4 | b | 1 (≥ left) | 2 | `cab` | 3 |
| 5 | c | 2 (≥ left) | 3 | `abc` | 3 |
| 6 | b | 4 (≥ left) | 5 | `cb` | 3 |
| 7 | b | 6 (≥ left) | 7 | `b` | 3 |

## C++ solution

@solution

## Why the code looks like this

- **`array<int,128>` instead of `unordered_map<char,int>`**: the input is ASCII, so a flat array is faster and simpler. If the input could be any byte, use 256 and index with `(unsigned char)c`, because a plain `char` can be negative.
- **`fill(-1)`**: −1 means "never seen", which is always `< left`.
- **Update `lastSeen` after moving `left`**, then measure `right - left + 1`.

## Complexity

- **Time O(n):** a single pass, with O(1) work per character.
- **Space O(1):** a fixed 128-entry table (O(min(n, alphabet)) in general).

## Edge cases and traps

- Empty string → 0. All the same character → 1.
- `"abba"` is the test that catches the missing `>= left` check.
- Spaces and symbols count as characters (`" "` → 1).

## How to say it in the interview

> "Sliding window with the invariant that the window has no duplicates. I store each character's last index, and when the new character's last index is inside the window, I jump left past it. Each step is O(1), so O(n) total, with a fixed-size table."

## Follow-ups to expect

- **At most k distinct characters:** same window, but keep counts and shrink while `distinct > k`.
- **Longest repeating character replacement:** window valid while `length - maxFreq <= k`.
- **Return the substring itself:** track `bestStart` along with `best`.
