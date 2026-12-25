#include "../solutions/day-05-search-in-rotated-sorted-array.cpp"
#include <cassert>
#include <algorithm>
int main(){ Solution s; vector<int> a{4,5,6,7,0,1,2}; assert(s.search(a,0)==4); assert(s.search(a,3)==-1); vector<int> b{1}; assert(s.search(b,0)==-1);
 for(int n=1;n<=8;n++) for(int r=0;r<n;r++){ vector<int> v(n); for(int i=0;i<n;i++) v[i]=2*i; rotate(v.begin(),v.begin()+r,v.end());
  for(int t=-1;t<=2*n;t++){ int want=-1; for(int i=0;i<n;i++) if(v[i]==t) want=i; assert(s.search(v,t)==want);} } }
