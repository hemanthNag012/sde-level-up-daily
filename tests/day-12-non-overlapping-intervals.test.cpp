#include "../solutions/day-12-non-overlapping-intervals.cpp"
#include <cassert>

// Optional sort-by-start variant shown in the write-up; tested so the page stays correct.
int eraseByStart(vector<vector<int>> intervals) {
    if (intervals.empty()) return 0;
    sort(intervals.begin(), intervals.end());
    int removed = 0, lastEnd = intervals[0][1];
    for (size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] >= lastEnd) lastEnd = intervals[i][1];
        else {
            ++removed;
            lastEnd = min(lastEnd, intervals[i][1]);   // keep whichever ends sooner
        }
    }
    return removed;
}

void check(vector<vector<int>> in, int expected) {
    Solution s;
    assert(eraseByStart(in) == expected);
    assert(s.eraseOverlapIntervals(in) == expected);
}

int main() {
    check({{1, 2}, {2, 3}, {3, 4}, {1, 3}}, 1);
    check({{1, 2}, {1, 2}, {1, 2}}, 2);
    check({{1, 2}, {2, 3}}, 0);                  // touching is allowed
    check({{1, 100}, {11, 22}, {1, 11}, {2, 12}}, 2);
    check({{-100, -2}, {5, 7}}, 0);
    check({{1, 10}, {2, 3}, {4, 5}}, 1);         // drop the long one, not the two short ones
    check({{5, 6}}, 0);
    check({}, 0);
}
