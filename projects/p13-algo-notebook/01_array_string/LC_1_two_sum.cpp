/*
 * LeetCode 1 两数之和
 * 难度: ★★☆☆☆ | 标签: 哈希表
 *
 * 【题目】
 * 给定数组 nums 和目标 target，找两个下标 i≠j 使得 nums[i]+nums[j]=target。
 * 保证有唯一解。n ≤ 10^4, nums[i] ∈ [-10^9, 10^9]。
 *
 * 【思路演进】
 * 1. 暴力 O(n²): 双重循环 → n=10^4 → 10^8 次比较 → 可能超时
 * 2. 排序+双指针 O(n·log n): 排完序下标乱了，要额外记原始下标
 * 3. 哈希表 O(n): 遍历时，对每个 nums[i] 问「target-nums[i] 见过了吗？」
 *    → 见过了直接返回 → 没见过往哈希表里记 nums[i]→i
 *
 * 【为什么哈希 O(1)？】
 * unordered_map 底层是哈希表。hash(key)→桶下标，一次计算+一次冲突处理，
 * 平均 O(1)。最坏 O(n) 当所有 key 冲突到同一桶——实际极少发生。
 *
 * 【复杂度】O(n) 时间, O(n) 空间
 * 【面试必问】为什么不用排序+双指针？→ 因为要返回原始下标。
 */

#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int, int> seen;  // value → index

    for (int i = 0; i < nums.size(); i++) {
        int need = target - nums[i];
        if (seen.count(need))       // 之前见过 need 吗？
            return {seen[need], i}; // 见过 → 返回两个下标
        seen[nums[i]] = i;          // 没见 → 记录当前值
    }
    return {};                      // 题目保证有解，不会到这
}
