#include "../solutions/day-11-kth-largest-element-in-an-array.cpp"
#include <cassert>
#include <climits>
#include <cstdlib>
#include <utility>

// Optional quickselect variant shown in the write-up; tested so the page stays correct.
int kthLargestQuickselect(vector<int> nums, int k) {
    int lo = 0, hi = (int)nums.size() - 1;
    int target = k - 1;                               // index in descending order
    while (true) {
        int pivot = nums[lo + rand() % (hi - lo + 1)];
        int bigger = lo, i = lo, smaller = hi;
        while (i <= smaller) {                        // three-way partition
            if (nums[i] > pivot) swap(nums[i++], nums[bigger++]);
            else if (nums[i] < pivot) swap(nums[i], nums[smaller--]);
            else ++i;
        }
        if (target < bigger) hi = bigger - 1;
        else if (target > smaller) lo = smaller + 1;
        else return pivot;
    }
}

void check(vector<int> in, int k, int expected) {
    Solution s;
    assert(s.findKthLargest(in, k) == expected);
    assert(kthLargestQuickselect(in, k) == expected);
}

int main() {
    check({3, 2, 1, 5, 6, 4}, 2, 5);
    check({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4);
    check({1}, 1, 1);
    check({2, 1}, 1, 2);
    check({2, 1}, 2, 1);                      // k == n gives the minimum
    check({7, 7, 7, 7}, 3, 7);                // all duplicates
    check({-1, -5, -3}, 2, -3);
    check({INT_MIN, INT_MAX, 0}, 1, INT_MAX);
    check({INT_MIN, INT_MAX, 0}, 3, INT_MIN);
}
