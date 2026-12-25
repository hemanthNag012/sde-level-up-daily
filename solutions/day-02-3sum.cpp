#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> result;
        int n = nums.size();

        for (int i = 0; i < n - 2; ++i) {
            if (nums[i] > 0) break;                          // smallest is positive: no zero sum left
            if (i > 0 && nums[i] == nums[i - 1]) continue;   // same first number = same triplets

            int lo = i + 1, hi = n - 1;
            while (lo < hi) {
                int sum = nums[i] + nums[lo] + nums[hi];
                if (sum < 0) {
                    ++lo;                                    // need bigger: move left pointer right
                } else if (sum > 0) {
                    --hi;                                    // need smaller: move right pointer left
                } else {
                    result.push_back({nums[i], nums[lo], nums[hi]});
                    ++lo; --hi;
                    while (lo < hi && nums[lo] == nums[lo - 1]) ++lo;   // skip duplicate seconds
                    while (lo < hi && nums[hi] == nums[hi + 1]) --hi;   // skip duplicate thirds
                }
            }
        }
        return result;
    }
};
