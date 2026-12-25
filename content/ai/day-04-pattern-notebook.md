---
day: 4
title: "Pattern notebook: Days 1–4"
summary: The one-page notebook you'll keep updating, with the signals, templates and traps for each pattern so far. Review it on Sundays.
---

## Why keep a pattern notebook

Interviews don't ask problems you've seen. They ask problems that **share a pattern** with ones you've seen. The skill that wins is recognition: *"this smells like prefix sums"* within the first 3 minutes. A notebook built in your own words, reviewed weekly, is how that recognition becomes automatic.

Today's 15-minute slot is for writing it. This page is a starter, so rewrite it in your words, because that's what makes it stick.

## How to write an entry

For each pattern, keep it to five lines:

1. **Signal:** words in the problem that point to it.
2. **Core idea:** one sentence.
3. **Template:** the skeleton code.
4. **Traps:** the bugs you've actually made.
5. **Problems:** the ones you solved, with dates.

## Arrays + hashing (Day 1)

- **Signal:** "have I seen X?", find a pair or complement, group equivalent items, count frequencies.
- **Core idea:** trade O(n) memory for O(1) lookups. For grouping, design a canonical key.
- **Template:**

```cpp
unordered_map<Key, Value> seen;
for (auto& x : input) {
    if (auto it = seen.find(partnerOf(x)); it != seen.end()) { /* use it */ }
    seen[keyOf(x)] = /* index or count */;
}
```

- **Traps:** `operator[]` inserts missing keys; check before insert so an element can't match itself; anagram keys need a separator.
- **Problems:** [Two Sum](../dsa/day-01-two-sum.html), [Group Anagrams](../dsa/day-01-group-anagrams.html).

## Two pointers (Day 2)

- **Signal:** sorted input (or sorting is allowed), pairs or triplets with a target, "maximize area/distance between two positions".
- **Core idea:** start at both ends and move the pointer that provably can't be part of a better answer.
- **Template:**

```cpp
int lo = 0, hi = n - 1;
while (lo < hi) {
    if (good(lo, hi)) { record(); ++lo; --hi; /* skip duplicates */ }
    else if (needBigger) ++lo;
    else --hi;
}
```

- **Traps:** duplicate skipping in 3Sum (both for `i` and after a match); `size_t` underflow with `n - 2`; moving the taller wall in Container With Most Water.
- **Problems:** [3Sum](../dsa/day-02-3sum.html), [Container With Most Water](../dsa/day-02-container-with-most-water.html).

## Sliding window (Day 3)

- **Signal:** longest or shortest **contiguous** substring or subarray where a condition holds, and the condition behaves monotonically as the window grows or shrinks.
- **Core idea:** `right` always advances. `left` advances to restore validity (longest) or while still valid (shortest).
- **Template:**

```cpp
for (int right = 0; right < n; ++right) {
    add(s[right]);
    while (/* window invalid (longest) or still valid (shortest) */) {
        /* for shortest: record here */
        remove(s[left++]);
    }
    /* for longest: record right - left + 1 here */
}
```

- **Traps:** `lastSeen[c] >= left` (the `"abba"` case); `missing` counter updates; calling `substr` inside the loop.
- **Problems:** [Longest Substring Without Repeating Characters](../dsa/day-03-longest-substring-without-repeating-characters.html), [Minimum Window Substring](../dsa/day-03-minimum-window-substring.html).

## Prefix sum (Day 4)

- **Signal:** subarray sum equals, divisible by, or balanced, **especially with negatives**; "everything except i"; repeated range-sum queries.
- **Core idea:** `sum(i..j) = P[j+1] − P[i]`, so turn subarray questions into pairs of prefixes, and often into Two Sum on prefixes.
- **Template:**

```cpp
unordered_map<long long, int> countOf{{0, 1}};
long long prefix = 0;
for (int x : nums) {
    prefix += x;
    if (auto it = countOf.find(prefix - k); it != countOf.end()) result += it->second;
    countOf[prefix]++;
}
```

- **Traps:** forgetting `{0: 1}`; inserting before looking up when `k = 0`; writing `answer[i] = left` after multiplying in Product Except Self.
- **Problems:** [Subarray Sum Equals K](../dsa/day-04-subarray-sum-equals-k.html), [Product of Array Except Self](../dsa/day-04-product-of-array-except-self.html).

## Quick decision table

| If the problem says… | Try first |
|---|---|
| pair / complement / seen before | Hash map |
| group by equivalence | Canonical key + hash map |
| sorted + pair / triplet | Two pointers |
| contiguous + longest / shortest + condition | Sliding window |
| contiguous + exact sum + negatives | Prefix sum + hash map |
| for each i, combine everything except i | Prefix and suffix passes |

## Sunday review routine

1. Cover the "core idea" lines and say each one from memory.
2. Re-solve the hardest problem of the week cold, timed (Minimum Window Substring is a good one).
3. Add one new trap you hit this week.

## Further reading

- [NeetCode 150](https://neetcode.io/practice/practice/neetcode150): Problems grouped by pattern, with free video solutions.
- [Striver's A2Z DSA sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/): C++ explanations from brute force to optimal, by topic.
