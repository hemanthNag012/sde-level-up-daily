#include "../solutions/day-03-longest-substring-without-repeating-characters.cpp"
#include <cassert>
int main(){ Solution s; assert(s.lengthOfLongestSubstring("abcabcbb")==3); assert(s.lengthOfLongestSubstring("bbbbb")==1);
 assert(s.lengthOfLongestSubstring("pwwkew")==3); assert(s.lengthOfLongestSubstring("")==0); assert(s.lengthOfLongestSubstring("abba")==2); assert(s.lengthOfLongestSubstring(" ")==1); }
