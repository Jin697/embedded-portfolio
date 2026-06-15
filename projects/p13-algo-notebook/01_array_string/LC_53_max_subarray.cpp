/*
 * LeetCode 53 最大子数组和
 * 难度: ★★☆☆☆ | 标签: 动态规划/贪心
 *
 * 【题目】
 * 给定整数数组，找和最大的连续子数组，返回和。n ≤ 10^5。
 *
 * 【思路】
 * Kadane 算法 O(n):
 * dp[i] = 以 nums[i] 结尾的最大子数组和
 * dp[i] = max(nums[i], dp[i-1]+nums[i])
 * → 要么自己另起炉灶（nums[i]），要么接着前面的（dp[i-1]+nums[i]）
 *
 * 空间优化: 只存一个 prev，不用整个 dp 数组 → O(1) 空间。
 *
 * 例: [-2,1,-3,4,-1,2,1,-5,4]
 * i=0: cur=-2, ans=-2
 * i=1: cur=max(1, -2+1)=1, ans=1
 * i=2: cur=max(-3, 1-3)=-2, ans=1
 * i=3: cur=max(4, -2+4)=4, ans=4   ← 新开始！
 * ...
 *
 * 【复杂度】O(n) 时间, O(1) 空间
 * 【面试追问】如果要返回子数组本身（而不仅是和），怎么改？
 *   → 多记 start 和 end 指针，cur 被 nums[i] 重置时 start=i。
 */

#include <vector>
using namespace std;

int maxSubArray(vector<int>& nums) {
    int cur = nums[0], ans = nums[0];
    for (int i = 1; i < nums.size(); i++) {
        cur = max(nums[i], cur + nums[i]);
        ans = max(ans, cur);
    }
    return ans;
}
