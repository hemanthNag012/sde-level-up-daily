#include <queue>
#include <vector>
#include <functional>
using namespace std;

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // Min-heap holding the k largest values seen so far.
        priority_queue<int, vector<int>, greater<int>> heap;
        for (int x : nums) {
            heap.push(x);
            if ((int)heap.size() > k) heap.pop();   // drop the smallest of the k + 1
        }
        return heap.top();                          // smallest of the top k = k-th largest
    }
};
