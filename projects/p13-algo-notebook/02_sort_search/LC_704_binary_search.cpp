/*
 * LeetCode 704 二分查找
 * 难度: ★★☆☆☆ | 标签: 二分查找
 *
 * 【题目】
 * 升序数组 nums 中找 target，返回下标，找不到返回 -1。
 *
 * 【思路】
 * 二分查找三要素：
 * 1. 循环条件: while (left <= right) → 搜索区间为 [left, right] 闭区间
 * 2. mid 计算: left + (right-left)/2 → 防溢出
 * 3. 收缩: left = mid+1 或 right = mid-1
 *
 * 【为什么 left + (right-left)/2 而不是 (left+right)/2？】
 * 当 left+right > INT_MAX 时溢出。Java/C++ 的 int 上限 21 亿。
 *
 * 【变式】找第一个 ≥target 的位置 → left = mid+1 改 right = mid
 *
 * 【复杂度】O(log n) 时间, O(1) 空间
 */

#include <vector>
using namespace std;

int search(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;  // 防溢出
        if (nums[mid] == target) return mid;
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
