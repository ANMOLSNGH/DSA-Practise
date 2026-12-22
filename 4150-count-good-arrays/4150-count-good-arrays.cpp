class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        int n = nums.size();
        int MOD = 1e9 + 7;
        int maxVal = *max_element(nums.begin(), nums.end());

     
        vector<vector<long long>> dp(n, vector<long long>(maxVal + 1, 0));

        
        for (int i = 1; i <= nums[0]; i++) {
            dp[0][i] = 1;
        }

        for (int i = 1; i < n; i++) {
            for (int j = 1; j <= nums[i]; j++) {
                if (j - 1 >= 1) dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
                dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
                if (j + 1 <= maxVal) dp[i][j] = (dp[i][j] + dp[i - 1][j + 1]) % MOD;
            }
        }

        long long ans = 0;
        for (int i = 1; i <= nums[n - 1]; i++) {
            ans = (ans + dp[n - 1][i]) % MOD;
        }
        return ans;
    }
};