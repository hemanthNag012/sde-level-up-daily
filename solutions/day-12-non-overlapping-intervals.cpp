#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        // Earliest end first: it leaves the most room for the rest.
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });

        int removed = 0, lastEnd = INT_MIN;
        for (const auto& iv : intervals) {
            if (iv[0] >= lastEnd) lastEnd = iv[1];   // compatible: keep it
            else ++removed;                          // overlaps the kept one: drop it
        }
        return removed;
    }
};
