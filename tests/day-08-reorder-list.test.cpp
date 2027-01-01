#include "../solutions/day-08-reorder-list.cpp"
#include <cassert>
#include <vector>
using namespace std;

// Optional O(n)-space variant shown in the write-up; tested so the page stays correct.
void reorderListWithArray(ListNode* head) {
    vector<ListNode*> nodes;
    for (ListNode* p = head; p; p = p->next) nodes.push_back(p);
    if (nodes.empty()) return;
    int i = 0, j = nodes.size() - 1;
    while (i < j) {
        nodes[i]->next = nodes[j];
        if (++i == j) break;
        nodes[j]->next = nodes[i];
        --j;
    }
    nodes[i]->next = nullptr;
}

vector<int> run(const vector<int>& in, void (*reorder)(ListNode*)) {
    vector<ListNode> pool(in.size());              // owns the nodes, so nothing leaks
    for (size_t i = 0; i < in.size(); ++i) {
        pool[i].val = in[i];
        pool[i].next = i + 1 < in.size() ? &pool[i + 1] : nullptr;
    }
    ListNode* head = in.empty() ? nullptr : &pool[0];
    reorder(head);
    vector<int> out;
    for (ListNode* p = head; p && out.size() <= in.size(); p = p->next) out.push_back(p->val);
    return out;
}

void check(const vector<int>& in, const vector<int>& expected) {
    assert(run(in, [](ListNode* h) { Solution s; s.reorderList(h); }) == expected);
    assert(run(in, reorderListWithArray) == expected);
}

int main() {
    check({1, 2, 3, 4}, {1, 4, 2, 3});
    check({1, 2, 3, 4, 5}, {1, 5, 2, 4, 3});
    check({1}, {1});
    check({1, 2}, {1, 2});
    check({1, 2, 3}, {1, 3, 2});
    check({7, 7, 7, 7}, {7, 7, 7, 7});
    check({}, {});
}
