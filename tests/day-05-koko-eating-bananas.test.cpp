#include "../solutions/day-05-koko-eating-bananas.cpp"
#include <cassert>
int main(){ Solution s; vector<int> a{3,6,7,11}; assert(s.minEatingSpeed(a,8)==4); vector<int> b{30,11,23,4,20}; assert(s.minEatingSpeed(b,5)==30); assert(s.minEatingSpeed(b,6)==23);
 vector<int> c{1000000000}; assert(s.minEatingSpeed(c,2)==500000000); }
