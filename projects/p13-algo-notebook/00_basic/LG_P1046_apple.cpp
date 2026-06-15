/*
 * 洛谷 P1046 陶陶摘苹果
 * 难度: ★☆☆☆☆ | 标签: 数组遍历
 *
 * 【题目】
 * 陶陶家的苹果树结了 10 个苹果，高度分别为 100~200。
 * 陶陶手伸直的最大高度 + 板凳 30cm，问能摘到几个苹果。
 *
 * 【思路】
 * 遍历 10 个苹果 → 比较苹果高度 ≤ (手高 + 30) → 计数
 * 这是最简单的「遍历+条件判断」模板题。
 *
 * 【复杂度】O(n) 时间, O(1) 空间
 * 【易错】苹果高度和手高单位一致，不需要转换
 */

#include <iostream>
using namespace std;

int main() {
    int apples[10];
    for (int i = 0; i < 10; i++) cin >> apples[i];

    int hand; cin >> hand;
    int reach = hand + 30;  // 加板凳高度

    int cnt = 0;
    for (int i = 0; i < 10; i++)
        if (apples[i] <= reach) cnt++;

    cout << cnt << endl;
    return 0;
}
