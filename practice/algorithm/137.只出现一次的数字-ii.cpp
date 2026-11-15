/*
 * @lc app=leetcode.cn id=137 lang=cpp
 *
 * [137] 只出现一次的数字 II
 */

// @lc code=start
class Solution
{
public:
    int singleNumber(vector<int>& nums)
    {
        int ret = 0;
        // 所有数字的对应比特位相加，出现不满足3的倍数的1的个数就是只出现一次的数的对应比特位
        // 所有重复的数字对应比特位中，一定有3n个0或者3n个1，加上单独出现在的数字的对应比特位个数一定不是3的倍数
        for (int i = 0; i < 32; i++)
        {
            int sum = 0;
            for (auto e : nums)
            {
                if (((e >> i) & 1) == 1)
                    sum++;
            }
            sum %= 3;
            if (sum == 1)
                ret |= (1 << i);
        }
        return ret;
    }
};
// @lc code=end
