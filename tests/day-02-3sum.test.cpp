#include "../solutions/day-02-3sum.cpp"
#include <cassert>
#include <set>
#include <random>
int main(){ Solution s; vector<int> a{-1,0,1,2,-1,-4}; auto r=s.threeSum(a);
 assert((r==vector<vector<int>>{{-1,-1,2},{-1,0,1}}));
 mt19937 g(1); for(int t=0;t<300;t++){ int n=g()%12; vector<int> v(n); for(auto&x:v) x=(int)(g()%11)-5;
  set<vector<int>> want; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++) if(v[i]+v[j]+v[k]==0){vector<int> q{v[i],v[j],v[k]}; sort(q.begin(),q.end()); want.insert(q);}
  auto got=s.threeSum(v); assert(set<vector<int>>(got.begin(),got.end())==want && got.size()==want.size()); } }
