#include "../solutions/day-01-two-sum.cpp"
#include <cassert>
int main(){ Solution s; vector<int> a{2,7,11,15}; auto r=s.twoSum(a,9); assert(r==vector<int>({0,1}));
 vector<int> b{3,2,4}; assert(s.twoSum(b,6)==vector<int>({1,2})); vector<int> c{3,3}; assert(s.twoSum(c,6)==vector<int>({0,1})); }
