/*
 * @lc app=leetcode.cn id=371 lang=cpp
 *
 * [371] 两整数之和
 */

// @lc code=start
class Solution
{
public:
    int getSum(int a, int b)
    {
        while (b != 0)
        {
            // 先异或加出无进位相加
            int x = a ^ b;
            // 按位与再左移算进位，需要无符号因为负数的左移没有定义
            unsigned int y = (a & b) << 1;
            // 进位为0表示已经加完
            a = x;
            b = y;
        }
        return a;
    }
};
// @lc code=end
