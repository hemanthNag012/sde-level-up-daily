#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        // value -> index of where we saw it
        unordered_map<int, int> seen;
        seen.reserve(nums.size());

        for (int i = 0; i < (int)nums.size(); ++i) {
            int need = target - nums[i];          // the partner we are looking for
            auto it = seen.find(need);
            if (it != seen.end()) {
                return {it->second, i};           // partner was seen earlier
            }
            seen[nums[i]] = i;                    // remember this value for later elements
        }
        return {};                                // problem guarantees one answer
    }
};
