#include <string>
#include <array>
#include <climits>
using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        if (t.empty() || s.size() < t.size()) return "";

        array<int, 128> need{};        // how many of each char the window still owes
        for (char c : t) need[c]++;
        int missing = t.size();        // total chars still owed

        int left = 0, bestStart = 0, bestLen = INT_MAX;
        for (int right = 0; right < (int)s.size(); ++right) {
            // Expand: take s[right] into the window.
            if (need[s[right]] > 0) missing--;
            need[s[right]]--;          // can go negative = surplus copies

            // Shrink while the window is still valid.
            while (missing == 0) {
                if (right - left + 1 < bestLen) {
                    bestLen = right - left + 1;
                    bestStart = left;
                }
                need[s[left]]++;
                if (need[s[left]] > 0) missing++;   // we just gave away a needed char
                left++;
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
    }
};
