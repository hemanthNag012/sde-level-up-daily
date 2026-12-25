#include "../solutions/day-04-product-of-array-except-self.cpp"
#include <cassert>
int main(){ Solution s; vector<int> a{1,2,3,4}; assert(s.productExceptSelf(a)==vector<int>({24,12,8,6}));
 vector<int> b{-1,1,0,-3,3}; assert(s.productExceptSelf(b)==vector<int>({0,0,9,0,0})); }
