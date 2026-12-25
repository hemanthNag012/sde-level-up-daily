#include <vector>
#include <string>
#include <array>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // key = letter counts written as a string, e.g. "1#0#0#...#"
        unordered_map<string, vector<string>> groups;

        for (const string& s : strs) {
            array<int, 26> count{};
            for (char c : s) count[c - 'a']++;

            string key;
            key.reserve(26 * 3);
            for (int n : count) {
                key += to_string(n);
                key += '#';                       // separator: "1#12#" is not "11#2#"
            }
            groups[key].push_back(s);
        }

        vector<vector<string>> result;
        result.reserve(groups.size());
        for (auto& [key, words] : groups) result.push_back(move(words));
        return result;
    }
};
