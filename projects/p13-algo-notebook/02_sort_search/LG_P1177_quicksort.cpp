/*
 * 洛谷 P1177 【模板】快速排序
 * 难度: ★★☆☆☆ | 标签: 排序/分治
 *
 * 【题目】
 * 对 n 个数从小到大排序。n ≤ 10^5, |ai| ≤ 10^9。
 *
 * 【思路】
 * 快速排序核心：选 pivot → 分区（小的放左，大的放右）→ 递归左右。
 * C++ STL 的 sort() 是快排+堆排+插入排序的混合（内省排序），直接调即可。
 * 本题用 STL sort 一行搞定，但手写快排模板也要会——面试手撕算法常考。
 *
 * 【手写快排注意】
 * - pivot 选中间值或随机，避免对已排序数组退化为 O(n²)
 * - Hoare 分区比 Lomuto 少交换
 *
 * 【复杂度】O(n·log n) 平均, O(n²) 最坏
 */

#include <iostream>
#include <algorithm>
using namespace std;

const int N = 100005;
int a[N];

void quicksort(int l, int r) {
    if (l >= r) return;
    int i = l - 1, j = r + 1;
    int pivot = a[(l + r) >> 1];  // 选中间值为 pivot
    while (i < j) {
        do i++; while (a[i] < pivot);
        do j--; while (a[j] > pivot);
        if (i < j) swap(a[i], a[j]);
    }
    quicksort(l, j);
    quicksort(j + 1, r);
}

int main() {
    ios::sync_with_stdio(false);  // 加速 IO，防 TLE
    int n; cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    quicksort(0, n - 1);
    // 实际刷题直接: sort(a, a + n);
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
    return 0;
}
