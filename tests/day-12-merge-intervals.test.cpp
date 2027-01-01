#include "../solutions/day-12-merge-intervals.cpp"
#include <cassert>
#include <map>

// Optional sweep-line variant shown in the write-up; tested so the page stays correct.
vector<vector<int>> mergeBySweep(const vector<vector<int>>& intervals) {
    map<int, int> change;                           // point -> net intervals opening there
    for (const auto& iv : intervals) {
        change[iv[0]]++;
        change[iv[1]]--;
    }
    vector<vector<int>> merged;
    int open = 0, start = 0;
    bool inside = false;
    for (auto [point, delta] : change) {
        if (!inside) { start = point; inside = true; }
        open += delta;
        if (open == 0) { merged.push_back({start, point}); inside = false; }
    }
    return merged;
}

void check(vector<vector<int>> in, const vector<vector<int>>& expected) {
    Solution s;
    assert(mergeBySweep(in) == expected);
    assert(s.merge(in) == expected);
}

int main() {
    check({{1, 3}, {2, 6}, {8, 10}, {15, 18}}, {{1, 6}, {8, 10}, {15, 18}});
    check({{1, 4}, {4, 5}}, {{1, 5}});              // touching counts as overlapping
    check({{1, 10}, {2, 3}, {4, 5}}, {{1, 10}});    // contained intervals
    check({{8, 10}, {1, 3}, {2, 4}}, {{1, 4}, {8, 10}});
    check({{1, 4}, {1, 4}}, {{1, 4}});
    check({{5, 5}}, {{5, 5}});                      // zero length
    check({{1, 2}, {3, 4}}, {{1, 2}, {3, 4}});
    check({}, {});
}
