/*
 * 洛谷 P1980 计数问题
 * 难度: ★☆☆☆☆ | 标签: 数位处理
 *
 * 【题目】
 * 1 到 n 的所有整数中，数字 x 出现了多少次？n≤1000000。
 *
 * 【思路】
 * 对 1~n 每个数，循环取个位 → 比较 → 除以 10 → 直到为 0。
 * 例如: 123 取各位: 3→2→1，分别比较是否为 x。
 *
 * 【复杂度】O(n·log n) — n≤10^6 够用
 * 【易错】当 x=0 且 n<10 时，0 不会出现在任何数中（因为从 1 开始）。
 */

#include <iostream>
using namespace std;

int main() {
    int n, x; cin >> n >> x;
    int ans = 0;

    for (int i = 1; i <= n; i++) {
        int t = i;
        while (t > 0) {
            if (t % 10 == x) ans++;  // 个位等于 x?
            t /= 10;                   // 去掉个位
        }
    }
    cout << ans << endl;
    return 0;
}
