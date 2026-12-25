#include "../solutions/day-02-container-with-most-water.cpp"
#include <cassert>
#include <random>
int main(){ Solution s; vector<int> a{1,8,6,2,5,4,8,3,7}; assert(s.maxArea(a)==49); vector<int> b{1,1}; assert(s.maxArea(b)==1);
 mt19937 g(2); for(int t=0;t<300;t++){ int n=2+g()%15; vector<int> v(n); for(auto&x:v) x=g()%20; int best=0;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) best=max(best,min(v[i],v[j])*(j-i)); assert(s.maxArea(v)==best);} }
