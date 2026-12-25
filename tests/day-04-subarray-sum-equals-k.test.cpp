#include "../solutions/day-04-subarray-sum-equals-k.cpp"
#include <cassert>
#include <random>
int main(){ Solution s; vector<int> a{1,1,1}; assert(s.subarraySum(a,2)==2); vector<int> b{1,2,3}; assert(s.subarraySum(b,3)==2);
 mt19937 g(3); for(int t=0;t<300;t++){ int n=1+g()%12; vector<int> v(n); for(auto&x:v) x=(int)(g()%7)-3; int k=(int)(g()%7)-3, c=0;
  for(int i=0;i<n;i++){int sum=0; for(int j=i;j<n;j++){sum+=v[j]; if(sum==k)c++;}} assert(s.subarraySum(v,k)==c);} }
