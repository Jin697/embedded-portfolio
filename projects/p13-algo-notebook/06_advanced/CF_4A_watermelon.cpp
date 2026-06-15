/*
 * Codeforces 4A Watermelon
 * 难度: ★☆☆☆☆ | 标签: 数学
 *
 * 【题目】
 * 把一个西瓜分成两份（重量为正整数），两份加起来等于总重量 w。
 * 问能不能分成两份都是偶数。
 *
 * 【思路】
 * w 必须是偶数，且 w>2（因为 2 只能分成 1+1，都是奇数）。
 * 任何大于 2 的偶数 w 可以分成 2+(w-2)，都是偶数。
 *
 * 【复杂度】O(1)
 * 【CF 特色】输入只有一行一个数，输出 "YES" 或 "NO"，大小写敏感！
 */

#include <iostream>
using namespace std;
int main() {
    int w; cin >> w;
    cout << (w % 2 == 0 && w > 2 ? "YES" : "NO") << endl;
    return 0;
}
