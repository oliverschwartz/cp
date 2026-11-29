class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        const int n = nums.size();

        vector<int> pref(n + 1, 0);
        for (int i = 1; i <= n; ++i)
        {
            pref[i] = pref[i - 1] + nums[i - 1];
        }

        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i)
        {
            dp[i][i] = nums[i];
        }

        for (int i = n - 2; i >= 0; --i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                const int subarr_sum = pref[j + 1] - pref[i];
                dp[i][j] = std::max(
                    subarr_sum - dp[i][j - 1],
                    subarr_sum - dp[i + 1][j]
                );
            }
        }

        const int total = pref.back();
        return dp[0][n - 1] >= (total - dp[0][n - 1]);
    }
};
