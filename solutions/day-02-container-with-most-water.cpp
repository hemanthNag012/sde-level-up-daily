#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        int lo = 0, hi = (int)height.size() - 1;
        int best = 0;

        while (lo < hi) {
            int h = min(height[lo], height[hi]);     // water is limited by the shorter wall
            best = max(best, h * (hi - lo));

            // Moving the taller wall can never help: width shrinks and height
            // is still capped by the shorter wall. So move the shorter one.
            if (height[lo] < height[hi]) ++lo;
            else --hi;
        }
        return best;
    }
};
