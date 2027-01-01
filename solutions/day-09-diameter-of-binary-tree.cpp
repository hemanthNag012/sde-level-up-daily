#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

class Solution {
    // Returns the height in nodes, and updates best with the longest path that bends here.
    int height(TreeNode* node, int& best) {
        if (!node) return 0;
        int left = height(node->left, best);
        int right = height(node->right, best);
        best = max(best, left + right);        // edges: left nodes + right nodes
        return 1 + max(left, right);           // the parent can only extend one side
    }

public:
    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;
        height(root, best);
        return best;
    }
};
