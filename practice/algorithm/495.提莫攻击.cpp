/*
 * @lc app=leetcode.cn id=495 lang=cpp
 *
 * [495] 提莫攻击
 */

// @lc code=start
class Solution
{
public:
    int findPoisonedDuration(vector<int>& timeSeries, int duration)
    {
        int n = timeSeries.size();
        int ret = 0;
        vector<int> m;
        // 把每次攻击的间隔时间差计算下来
        for (int i = 1; i < timeSeries.size(); i++)
        {
            m.push_back(timeSeries[i] - timeSeries[i - 1]);
        }
        // 如果时间差大于等于中毒时间，说明攻击间隔之间会受到完整的中毒时间
        // 如果时间差小于中毒时间，说明中毒会被重置，时间差内的中毒时间就是duration
        for (auto e : m)
        {
            if (e >= duration)
                ret += duration;
            else
            {
                ret += e;
            }
        }
        // 最后一次攻击会有完整的duration时间
        ret += duration;
        return ret;
    }
};
// @lc code=end
