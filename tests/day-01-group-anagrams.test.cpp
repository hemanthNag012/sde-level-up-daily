#include "../solutions/day-01-group-anagrams.cpp"
#include <cassert>
#include <algorithm>
int main(){ Solution s; vector<string> a{"eat","tea","tan","ate","nat","bat"}; auto r=s.groupAnagrams(a);
 for(auto&g:r){ sort(g.begin(),g.end()); }
 sort(r.begin(),r.end());
 assert((r==vector<vector<string>>{{"ate","eat","tea"},{"bat"},{"nat","tan"}}));
 vector<string> b{""}; assert(s.groupAnagrams(b).size()==1); }
