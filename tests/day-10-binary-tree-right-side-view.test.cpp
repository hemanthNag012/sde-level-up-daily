#include "../solutions/day-10-binary-tree-right-side-view.cpp"
#include <cassert>

// Optional DFS variant shown in the write-up; tested so the page stays correct.
void visit(TreeNode* node, size_t depth, vector<int>& view) {
    if (!node) return;
    if (depth == view.size()) view.push_back(node->val);   // first node seen at this depth
    visit(node->right, depth + 1, view);
    visit(node->left, depth + 1, view);
}

void check(TreeNode* root, const vector<int>& expected) {
    Solution s;
    assert(s.rightSideView(root) == expected);
    vector<int> view;
    visit(root, 0, view);
    assert(view == expected);
}

int main() {
    check(nullptr, {});

    TreeNode single(1);
    check(&single, {1});

    TreeNode n5(5), n4(4), n2(2, nullptr, &n5), n3(3, nullptr, &n4), n1(1, &n2, &n3);
    check(&n1, {1, 3, 4});

    // The left side is deeper, so part of it shows.
    TreeNode d(5), c(4, &d), b(2, &c), e(3), a(1, &b, &e);
    check(&a, {1, 3, 4, 5});

    TreeNode l3(3), l2(2, &l3), l1(1, &l2);                // left-only chain
    check(&l1, {1, 2, 3});
}
