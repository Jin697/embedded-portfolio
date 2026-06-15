/*
 * 洛谷 P1216 [USACO1.5] 数字三角形
 * 难度: ★★☆☆☆ | 标签: 动态规划入门
 *
 * 【题目】
 *        7
 *       3 8
 *      8 1 0
 *     2 7 4 4
 * 从顶部出发，每次向下走左下方或右下方，求路径数字之和最大。
 *
 * 【思路】
 * dp[i][j] = 走到第 i 行第 j 列时的最大和
 * dp[i][j] = a[i][j] + max(dp[i-1][j-1], dp[i-1][j])
 * 答案 = max(dp[n][j]), j=0..n-1
 *
 * 空间优化: 从下往上推，只用一个一维数组。
 *
 * 【DP 的核心思维】
 * 1. 定义状态 (dp[i][j] 表示什么)
 * 2. 找转移方程 (当前状态怎么从子问题推导)
 * 3. 初始化 + 边界处理
 * 4. 按正确顺序递推
 *
 * 【复杂度】O(n²) 时间, O(n) 空间（滚动数组）
 */

#include <iostream>
#include <algorithm>
using namespace std;

const int N = 1005;
int a[N][N], dp[N][N];

int main() {
    int n; cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i; j++)
            cin >> a[i][j];

    dp[1][1] = a[1][1];
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            if (j == 1)
                dp[i][j] = dp[i-1][j] + a[i][j];           // 最左列
            else if (j == i)
                dp[i][j] = dp[i-1][j-1] + a[i][j];         // 最右列
            else
                dp[i][j] = max(dp[i-1][j-1], dp[i-1][j]) + a[i][j];
        }
    }

    int ans = 0;
    for (int j = 1; j <= n; j++) ans = max(ans, dp[n][j]);
    cout << ans << endl;
    return 0;
}
