/*
 * LeetCode 200 岛屿数量
 * 难度: ★★★☆☆ | 标签: DFS/BFS/图遍历
 *
 * 【题目】
 * 二维网格，'1'=陆地，'0'=水。求岛屿数量（上下左右连通的陆地为一个岛）。
 *
 * 【思路】
 * DFS 淹没法: 遇到 '1' → 计数+1 → 把与之连通的所有 '1' 都改成 '0'（淹没）。
 * 这样每个岛只会被计数一次。BFS 同理，只是用队列。
 *
 * DFS vs BFS 选择:
 *   DFS: 代码短（递归），但深度过大可能爆栈（本题最多 300×300=90000，安全）
 *   BFS: 用队列，不会爆栈，适合网格大的场景
 *
 * 【复杂度】O(m×n) 时间（每个格子访问一次），O(m×n) 空间（递归栈）
 * 【面试追问】如果网格极大（10^6 × 10^6）怎么办？→ 并查集 (Union-Find)
 */

#include <vector>
#include <queue>
using namespace std;

class Solution {
    int m, n;
    int dir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

    void dfs(vector<vector<char>>& grid, int r, int c) {
        if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == '0')
            return;
        grid[r][c] = '0';  // 淹没当前陆地
        for (auto& d : dir)
            dfs(grid, r + d[0], c + d[1]);
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        m = grid.size(); n = grid[0].size();
        int cnt = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == '1') {
                    cnt++;         // 发现新岛
                    dfs(grid, i, j); // 淹没整个岛
                }
        return cnt;
    }
};
