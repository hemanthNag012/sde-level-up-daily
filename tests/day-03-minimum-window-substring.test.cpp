#include "../solutions/day-03-minimum-window-substring.cpp"
#include <cassert>
int main(){ Solution s; assert(s.minWindow("ADOBECODEBANC","ABC")=="BANC"); assert(s.minWindow("a","a")=="a"); assert(s.minWindow("a","aa")=="");
 assert(s.minWindow("aa","aa")=="aa"); assert(s.minWindow("ab","b")=="b"); }
