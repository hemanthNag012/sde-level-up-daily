#include <vector>
using namespace std;

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> wait(n, 0);        // 0 stays if no warmer day ever comes
        vector<int> st;                // indices still waiting; their temps never rise bottom to top

        for (int i = 0; i < n; ++i) {
            // Today answers every colder day on top of the stack.
            while (!st.empty() && temperatures[i] > temperatures[st.back()]) {
                wait[st.back()] = i - st.back();
                st.pop_back();
            }
            st.push_back(i);           // today now waits for its own warmer day
        }
        return wait;
    }
};
