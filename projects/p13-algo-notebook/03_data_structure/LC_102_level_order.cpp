/*
 * LeetCode 102 二叉树的层序遍历
 * 难度: ★★☆☆☆ | 标签: BFS/队列
 *
 * 【题目】
 * 二叉树按层输出，每层一个数组。例:
 *     3
 *    / \
 *   9  20
 *     /  \
 *    15   7
 * → [[3],[9,20],[15,7]]
 *
 * 【思路】
 * BFS (广度优先搜索) = 一层一层往外扩散。
 * 队列里存当前层的所有节点 → 出队时把下一层节点入队。
 *
 * BFS vs DFS:
 *   BFS 用队列，按层遍历，适合找最短路径
 *   DFS 用递归/栈，一条路走到黑，适合遍历所有可能
 *
 * 【复杂度】O(n) 时间（每个节点进出队一次），O(n) 空间
 */

#include <vector>
#include <queue>
using namespace std;

struct TreeNode { int val; TreeNode *l, *r; TreeNode(int x) : val(x), l(nullptr), r(nullptr) {} };

vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    if (!root) return ans;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = q.size();               // 当前层节点数
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->l) q.push(node->l);
            if (node->r) q.push(node->r);
        }
        ans.push_back(level);
    }
    return ans;
}
