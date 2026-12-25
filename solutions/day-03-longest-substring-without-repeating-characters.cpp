#include <string>
#include <array>
#include <algorithm>
using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        array<int, 128> lastSeen;      // last index of each ASCII character
        lastSeen.fill(-1);

        int best = 0, left = 0;
        for (int right = 0; right < (int)s.size(); ++right) {
            char c = s[right];
            // If c is already inside the window, jump left past its last copy.
            if (lastSeen[c] >= left) left = lastSeen[c] + 1;
            lastSeen[c] = right;
            best = max(best, right - left + 1);
        }
        return best;
    }
};
