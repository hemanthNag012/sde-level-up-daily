#include "../solutions/day-10-validate-binary-search-tree.cpp"
#include <cassert>
#include <vector>

// Optional in-order variant shown in the write-up; tested so the page stays correct.
bool isValidInorder(TreeNode* root) {
    vector<TreeNode*> st;
    TreeNode* node = root;
    TreeNode* prev = nullptr;
    while (node || !st.empty()) {
        while (node) { st.push_back(node); node = node->left; }
        node = st.back();
        st.pop_back();
        if (prev && node->val <= prev->val) return false;   // must strictly increase
        prev = node;
        node = node->right;
    }
    return true;
}

void check(TreeNode* root, bool expected) {
    Solution s;
    assert(s.isValidBST(root) == expected);
    assert(isValidInorder(root) == expected);
}

int main() {
    check(nullptr, true);

    TreeNode a1(1), a3(3), a2(2, &a1, &a3);
    check(&a2, true);

    TreeNode b3(3), b6(6), b4(4, &b3, &b6), b1(1), b5(5, &b1, &b4);
    check(&b5, false);

    // Each parent-child pair looks fine, but 3 sits in the right subtree of 5.
    TreeNode c3(3), c7(7), c6(6, &c3, &c7), c4(4), c5(5, &c4, &c6);
    check(&c5, false);

    TreeNode d1(2), d2(2, &d1);                 // duplicates are not allowed
    check(&d2, false);

    TreeNode lo(INT_MIN), hi(INT_MAX), mid(0, &lo, &hi);
    check(&mid, true);
    TreeNode onlyMax(INT_MAX);
    check(&onlyMax, true);
}
