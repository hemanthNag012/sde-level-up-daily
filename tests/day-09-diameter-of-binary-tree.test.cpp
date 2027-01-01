#include "../solutions/day-09-diameter-of-binary-tree.cpp"
#include <cassert>
#include <unordered_map>
#include <vector>

// Optional iterative variant shown in the write-up; tested so the page stays correct.
int diameterIterative(TreeNode* root) {
    int best = 0;
    unordered_map<TreeNode*, int> h{{nullptr, 0}};
    vector<pair<TreeNode*, bool>> st{{root, false}};
    while (!st.empty()) {
        auto [node, childrenDone] = st.back();
        st.pop_back();
        if (!node) continue;
        if (!childrenDone) {
            st.push_back({node, true});          // come back after the children
            st.push_back({node->left, false});
            st.push_back({node->right, false});
        } else {
            int l = h[node->left], r = h[node->right];
            best = max(best, l + r);
            h[node] = 1 + max(l, r);
        }
    }
    return best;
}

void check(TreeNode* root, int expected) {
    Solution s;
    assert(s.diameterOfBinaryTree(root) == expected);
    assert(diameterIterative(root) == expected);
}

int main() {
    check(nullptr, 0);

    TreeNode single(1);
    check(&single, 0);

    TreeNode n4(4), n5(5), n3(3), n2(2, &n4, &n5), n1(1, &n2, &n3);
    check(&n1, 3);                                 // 4-2-1-3

    TreeNode c3(3), c2(2, &c3), c1(1, &c2);
    check(&c1, 2);                                 // a straight chain

    // The longest path does not pass through the root.
    TreeNode a(7), b(8), c(5, &a), d(6, nullptr, &b), sub(4, &c, &d), top(1, &sub);
    check(&top, 4);
}
