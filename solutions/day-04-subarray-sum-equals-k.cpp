#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        // prefix sum value -> how many times we have seen it
        unordered_map<long long, int> countOf;
        countOf[0] = 1;                // the empty prefix, so subarrays starting at 0 count

        long long prefix = 0;
        int result = 0;
        for (int x : nums) {
            prefix += x;
            // sum(j+1..i) = prefix[i] - prefix[j] = k  =>  prefix[j] = prefix[i] - k
            auto it = countOf.find(prefix - k);
            if (it != countOf.end()) result += it->second;
            countOf[prefix]++;
        }
        return result;
    }
};
