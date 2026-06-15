/*
 * 洛谷 P1420 最长连号
 * 难度: ★☆☆☆☆ | 标签: 循环/模拟
 *
 * 【题目】
 * 输入 n 个正整数，求最长连续递增子段的长度。
 * 例: 1 5 6 2 3 4 → 最长连续递增是 2 3 4，输出 3。
 *
 * 【思路】
 * 用一个计数器 len，当前数=前一个数+1 则 len++，否则 len=1。
 * 每次用 max() 更新最大值。
 * 关键: 只需要记住「前一个数」，不需要存整个数组。
 *
 * 【复杂度】O(n) 时间, O(1) 空间（只记 prev 和 len）
 * 【易错】连号判断是 prev+1==cur，不是 prev<cur！
 */

#include <iostream>
using namespace std;

int main() {
    int n; cin >> n;

    int prev, cur;
    cin >> prev;              // 第一个数
    int len = 1, ans = 1;

    for (int i = 1; i < n; i++) {
        cin >> cur;
        if (cur == prev + 1)  // 连续递增
            len++;
        else
            len = 1;           // 断了，重新开始
        ans = max(ans, len);
        prev = cur;
    }
    cout << ans << endl;
    return 0;
}
