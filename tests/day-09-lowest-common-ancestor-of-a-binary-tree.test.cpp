#include "../solutions/day-09-lowest-common-ancestor-of-a-binary-tree.cpp"
#include <cassert>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

// Optional parent-map variant shown in the write-up; tested so the page stays correct.
TreeNode* lcaWithParents(TreeNode* root, TreeNode* p, TreeNode* q) {
    unordered_map<TreeNode*, TreeNode*> parent{{root, nullptr}};
    vector<TreeNode*> st{root};
    while (!parent.count(p) || !parent.count(q)) {
        TreeNode* node = st.back();
        st.pop_back();
        for (TreeNode* child : {node->left, node->right})
            if (child) { parent[child] = node; st.push_back(child); }
    }
    unordered_set<TreeNode*> ancestors;
    for (; p; p = parent[p]) ancestors.insert(p);
    while (!ancestors.count(q)) q = parent[q];
    return q;
}

void check(TreeNode* root, TreeNode* p, TreeNode* q, TreeNode* expected) {
    Solution s;
    assert(s.lowestCommonAncestor(root, p, q) == expected);
    assert(s.lowestCommonAncestor(root, q, p) == expected);
    assert(lcaWithParents(root, p, q) == expected);
}

int main() {
    TreeNode n7(7), n4(4), n6(6), n2(2, &n7, &n4), n5(5, &n6, &n2);
    TreeNode n0(0), n8(8), n1(1, &n0, &n8), n3(3, &n5, &n1);

    check(&n3, &n5, &n1, &n3);   // different sides of the root
    check(&n3, &n5, &n4, &n5);   // one node is the ancestor of the other
    check(&n3, &n7, &n4, &n2);   // siblings
    check(&n3, &n6, &n4, &n5);   // cousins
    check(&n3, &n7, &n8, &n3);
    check(&n3, &n3, &n0, &n3);   // the root itself

    TreeNode b(2), a(1, &b);
    check(&a, &a, &b, &a);       // two-node tree
}
