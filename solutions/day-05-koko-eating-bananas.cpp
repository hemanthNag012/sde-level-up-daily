#include <vector>
#include <algorithm>
using namespace std;

class Solution {
    // Hours needed at speed k: each pile takes ceil(pile / k) hours.
    long long hoursAt(const vector<int>& piles, int k) {
        long long hours = 0;
        for (int p : piles) hours += (p + (long long)k - 1) / k;
        return hours;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int lo = 1, hi = *max_element(piles.begin(), piles.end());

        // Find the smallest k with hoursAt(k) <= h.
        // hoursAt only goes down as k goes up, so the answers look like
        // F F F F T T T: binary search for the first T.
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (hoursAt(piles, mid) <= h) hi = mid;     // mid works: try slower
            else lo = mid + 1;                          // too slow: must eat faster
        }
        return lo;
    }
};
