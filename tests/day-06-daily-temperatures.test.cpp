#include "../solutions/day-06-daily-temperatures.cpp"
#include <cassert>
#include <climits>

// Optional O(1)-extra-space variant shown in the write-up; tested so the page stays correct.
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

void check(vector<int> in, const vector<int>& expected) {
    Solution s;
    assert(s.dailyTemperatures(in) == expected);
    assert(dailyTemperaturesJump(in) == expected);
}

int main() {
    check({73, 74, 75, 71, 69, 72, 76, 73}, {1, 1, 4, 2, 1, 1, 0, 0});
    check({30, 40, 50, 60}, {1, 1, 1, 0});
    check({30, 60, 90}, {1, 1, 0});
    check({90, 80, 70}, {0, 0, 0});           // strictly falling: nobody gets an answer
    check({70, 70, 70, 71}, {3, 2, 1, 0});    // equal is not warmer
    check({50}, {0});
    check({}, {});
}
