#include "../solutions/day-06-largest-rectangle-in-histogram.cpp"
#include <cassert>

// Optional two-boundary-arrays variant shown in the write-up; tested so the page stays correct.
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

void check(vector<int> in, int expected) {
    Solution s;
    assert(s.largestRectangleArea(in) == expected);
    assert(largestRectangleTwoArrays(in) == expected);
}

int main() {
    check({2, 1, 5, 6, 2, 3}, 10);
    check({2, 4}, 4);
    check({5}, 5);
    check({}, 0);
    check({0, 0}, 0);
    check({1, 2, 3, 4, 5}, 9);       // increasing: everything is resolved by the final flush
    check({5, 4, 3, 2, 1}, 9);
    check({3, 3, 3, 3}, 12);         // equal heights
    check({2, 1, 2}, 3);             // the best rectangle spans the short bar
}
