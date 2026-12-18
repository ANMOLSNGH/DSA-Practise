class Solution {
public:
    int maxValue(vector<vector<int>>& events, int k) {
        int n = events.size();

        sort(events.begin(), events.end(),
            [&](const vector<int>& a, const vector<int>& b) {
                return a[1] < b[1];
            });

        vector<vector<int>> dp(n+1, vector<int>(k+1));

        for(int i = 1; i <= n; i++) {

            int indx = lower_bound(
                events.begin(), events.begin() + i - 1,
                events[i-1][0],
                [](const vector<int>& a, int start) {
                    return a[1] < start;
                }
            ) - events.begin() - 1;

            for(int j = 1; j <= k; j++) {

                // Skip
                dp[i][j] = dp[i-1][j];

                // Take
                int take = events[i-1][2];

                if(indx >= 0)
                    take += dp[indx+1][j-1];

                dp[i][j] = max(dp[i][j], take);
            }
        }

        return dp[n][k];
    }
};