---
day: 7
title: "Week 1 review: pattern notebook update"
summary: Sunday routine. Three problems to re-solve cold, notebook entries for binary search and monotonic stack, and a short recall test on the week's design and AI topics.
---

## Why a review day

Solving a problem once builds familiarity, not recall. Retrieving it from memory a few days later is what makes it stick, so today has no new topics.

## Re-solve cold: the three hardest of the week

A suggested set. Swap in any problem that actually gave you more trouble.

| Problem | Why it's worth redoing | Say before coding |
|---|---|---|
| [Minimum Window Substring](../dsa/day-03-minimum-window-substring.html) | The `missing` counter is easy to get wrong | What does a negative count mean? |
| [Largest Rectangle in Histogram](../dsa/day-06-largest-rectangle-in-histogram.html) | Boundaries and the sentinel | Which two bars bound the popped one? |
| [Search in Rotated Sorted Array](../dsa/day-05-search-in-rotated-sorted-array.html) | Off-by-one errors around the sorted half | Which half is sorted, and is the target inside it? |

Rules: 25 minutes each, no notes, talk out loud, dry run before saying "done". Mark each one **clean**, **slow** or **failed**, and redo the failed ones next Sunday.

## New notebook entry: binary search (Day 5)

- **Signal:** sorted or rotated input, or "minimum value such that…" with a yes/no check that flips once.
- **Core idea:** keep an invariant about where the answer is, and halve the range.
- **Template (first true):**

```cpp
int lo = low, hi = high;
while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (ok(mid)) hi = mid;
    else lo = mid + 1;
}
return lo;
```

- **Traps:** mixing `lo <= hi` with `hi = mid`; overflow in the check function.
- **Problems:** [Search in Rotated Sorted Array](../dsa/day-05-search-in-rotated-sorted-array.html), [Koko Eating Bananas](../dsa/day-05-koko-eating-bananas.html).

## New notebook entry: monotonic stack (Day 6)

- **Signal:** next or previous greater or smaller element, span, how far something extends.
- **Core idea:** keep indices that are still waiting for an answer; each new element resolves the ones it beats.
- **Template:**

```cpp
vector<int> st;                          // indices
for (int i = 0; i < n; ++i) {
    while (!st.empty() && a[i] > a[st.back()]) {
        /* a[i] is the next greater element of st.back() */
        st.pop_back();
    }
    st.push_back(i);
}
```

- **Traps:** `>` versus `>=` with duplicates; forgetting the leftovers or the sentinel.
- **Problems:** [Daily Temperatures](../dsa/day-06-daily-temperatures.html), [Largest Rectangle in Histogram](../dsa/day-06-largest-rectangle-in-histogram.html).

## Recall test: answer without looking

1. What does temperature change in an LLM's output?
2. Why normalize embeddings before comparing them?
3. Cache-aside on a write: update or delete the key, and why?
4. What does consistent hashing improve over `hash % N`?
5. In CAP, when exactly do you have to choose?
6. Why measure retrieval and generation separately in RAG?
7. One downside of very small chunks?

Anything you can't answer in two sentences goes back on the list for the next warm-up.

## The week on one line each

| Day | Trigger → pattern |
|---|---|
| 1 | Seen this before? → hash map |
| 2 | Sorted, pair target → two pointers |
| 3 | Longest or shortest contiguous → sliding window |
| 4 | Exact subarray sum with negatives → prefix sum + map |
| 5 | Monotonic yes/no → binary search on the answer |
| 6 | Next greater or smaller → monotonic stack |

## Further reading

- [Retrieval practice](https://www.retrievalpractice.org/): why testing yourself beats re-reading.
- [NeetCode 150](https://neetcode.io/practice/practice/neetcode150): problems grouped by pattern for extra reps.
