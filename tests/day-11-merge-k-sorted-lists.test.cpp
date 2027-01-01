#include "../solutions/day-11-merge-k-sorted-lists.cpp"
#include <cassert>
#include <deque>

// Optional divide-and-conquer variant shown in the write-up; tested so the page stays correct.
ListNode* mergeTwo(ListNode* a, ListNode* b) {
    ListNode dummy;
    ListNode* tail = &dummy;
    while (a && b) {
        ListNode*& smaller = (b->val < a->val) ? b : a;
        tail->next = smaller;
        tail = smaller;
        smaller = smaller->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

ListNode* mergeKByPairs(vector<ListNode*> lists) {
    if (lists.empty()) return nullptr;
    for (size_t step = 1; step < lists.size(); step *= 2)
        for (size_t i = 0; i + step < lists.size(); i += 2 * step)
            lists[i] = mergeTwo(lists[i], lists[i + step]);
    return lists[0];
}

vector<ListNode*> build(const vector<vector<int>>& in, deque<ListNode>& pool) {
    vector<ListNode*> heads;
    for (const auto& values : in) {
        ListNode dummy;
        ListNode* tail = &dummy;
        for (int v : values) {
            pool.emplace_back(v);                 // deque keeps addresses stable
            tail->next = &pool.back();
            tail = tail->next;
        }
        heads.push_back(dummy.next);
    }
    return heads;
}

vector<int> values(ListNode* head) {
    vector<int> out;
    for (; head; head = head->next) out.push_back(head->val);
    return out;
}

void check(const vector<vector<int>>& in, const vector<int>& expected) {
    Solution s;
    deque<ListNode> pool1, pool2;
    auto a = build(in, pool1);
    assert(values(s.mergeKLists(a)) == expected);
    assert(values(mergeKByPairs(build(in, pool2))) == expected);
}

int main() {
    check({{1, 4, 5}, {1, 3, 4}, {2, 6}}, {1, 1, 2, 3, 4, 4, 5, 6});
    check({}, {});
    check({{}}, {});
    check({{}, {1}, {}}, {1});
    check({{5}}, {5});
    check({{-3, 0}, {-5, 10}, {-1}}, {-5, -3, -1, 0, 10});
    check({{2, 2}, {2}, {2, 2}}, {2, 2, 2, 2, 2});
}
