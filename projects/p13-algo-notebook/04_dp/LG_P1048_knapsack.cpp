/*
 * 洛谷 P1048 采药 (01背包模板)
 * 难度: ★★★☆☆ | 标签: 动态规划/01背包
 *
 * 【题目】
 * 山洞里有 M 株草药，每株有采摘时间 t[i] 和价值 v[i]。
 * 总可用时间 T。求能采到的最大总价值。
 *
 * 【思路】
 * dp[j] = 用 j 时间能获得的最大价值
 * 对每株草药，倒序更新：dp[j] = max(dp[j], dp[j-t[i]]+v[i])
 *
 * 为什么倒序？
 * 正序: dp[j] 用的 dp[j-t[i]] 是刚更新过的 → 同一物品被用了多次 → 变成完全背包
 * 倒序: dp[j] 用的 dp[j-t[i]] 是上一层循环的值 → 每个物品只用一次
 *
 * 这是 01 背包最核心的理解点，面试常问！
 *
 * 【复杂度】O(T·M) 时间, O(T) 空间
 */

#include <iostream>
#include <algorithm>
using namespace std;

const int N = 1005;
int dp[N];  // dp[j] = 容量 j 时的最大价值

int main() {
    int T, M; cin >> T >> M;
    for (int i = 1; i <= M; i++) {
        int t, v; cin >> t >> v;
        for (int j = T; j >= t; j--)    // 倒序！
            dp[j] = max(dp[j], dp[j-t] + v);
    }
    cout << dp[T] << endl;
    return 0;
}
