struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {}
};

class Solution {
public:
    void reorderList(ListNode* head) {
        if (!head || !head->next) return;

        // 1. Find the middle: slow stops at the end of the first half.
        ListNode *slow = head, *fast = head;
        while (fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // 2. Cut, then reverse the second half.
        ListNode* second = slow->next;
        slow->next = nullptr;
        ListNode* prev = nullptr;
        while (second) {
            ListNode* next = second->next;
            second->next = prev;
            prev = second;
            second = next;
        }

        // 3. Weave: one from the front, one from the reversed back.
        ListNode* first = head;
        while (prev) {
            ListNode* a = first->next;
            ListNode* b = prev->next;
            first->next = prev;
            prev->next = a;
            first = a;
            prev = b;
        }
    }
};
