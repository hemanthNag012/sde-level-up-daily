#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size(), best = 0;
        vector<int> st;                           // indices whose heights strictly increase

        // i == n acts as a bar of height 0 that flushes the stack.
        for (int i = 0; i <= n; ++i) {
            int h = (i == n) ? 0 : heights[i];
            while (!st.empty() && heights[st.back()] >= h) {
                int height = heights[st.back()];
                st.pop_back();
                int left = st.empty() ? -1 : st.back();   // first shorter bar on the left
                best = max(best, height * (i - left - 1));
            }
            st.push_back(i);
        }
        return best;
    }
};
