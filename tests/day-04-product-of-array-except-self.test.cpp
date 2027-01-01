#include "../solutions/day-04-product-of-array-except-self.cpp"
#include <cassert>

// Optional single-loop variant shown in the write-up; tested so the page stays correct.
vector<int> productExceptSelfOneLoop(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n, 1);
    int left = 1, right = 1;
    for (int i = 0; i < n; i++) {
        int j = n - 1 - i;
        ans[i] *= left;   left  *= nums[i];
        ans[j] *= right;  right *= nums[j];
    }
    return ans;
}

int main(){ Solution s; vector<int> a{1,2,3,4}; assert(s.productExceptSelf(a)==vector<int>({24,12,8,6}));
 vector<int> b{-1,1,0,-3,3}; assert(s.productExceptSelf(b)==vector<int>({0,0,9,0,0}));
 assert(productExceptSelfOneLoop(a)==vector<int>({24,12,8,6}));
 assert(productExceptSelfOneLoop(b)==vector<int>({0,0,9,0,0}));
 vector<int> c{2,3}; assert(productExceptSelfOneLoop(c)==vector<int>({3,2}));
 vector<int> d{1,2,3,4,5}; assert(productExceptSelfOneLoop(d)==vector<int>({120,60,40,30,24})); }
