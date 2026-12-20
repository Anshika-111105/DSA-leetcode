class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long ans = 0, cur = 0;  // cur: the sum of ranges of all subarrays that end here
        vector<pair<long long, int>> highs, lows;  // (value, how many starts have it as their max / min)
        for (long long x : nums) {
            int cnt = 1;
            while (!highs.empty() && highs.back().first <= x) {
                auto [v, c] = highs.back();
                highs.pop_back();
                cur += (x - v) * c;  // for these starts the max grows from v to x
                cnt += c;
            }
            highs.emplace_back(x, cnt);

            cnt = 1;
            while (!lows.empty() && lows.back().first >= x) {
                auto [v, c] = lows.back();
                lows.pop_back();
                cur += (v - x) * c;  // for these starts the min drops from v to x
                cnt += c;
            }
            lows.emplace_back(x, cnt);

            ans += cur;
        }

        return ans;
    }
};