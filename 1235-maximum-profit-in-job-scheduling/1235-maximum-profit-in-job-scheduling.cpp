class Solution {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = profit.size();
        vector<vector<int>>combined(n,vector<int>(3));
        for(int i = 0;i<n;i++) {
            combined[i][0] = startTime[i];
            combined[i][1] = endTime[i];
            combined[i][2] = profit[i];
        }

    sort(combined.begin(), combined.end(), [&](vector<int>& a, vector<int>& b) {
    return a[1] < b[1];
});

        vector<int>dp(n+1);
        dp[0] = 0;
        for(int i = 1;i<=n;i++) {
        // skip;
        dp[i] = dp[i-1];
        int j = upper_bound(combined.begin(), combined.begin() + i - 1, combined[i-1][0],[](int start, const vector<int>& a) {
            return start < a[1];
        }) - combined.begin() - 1;
        int take = combined[i-1][2];
        if(j>=0) {
            take += dp[j+1];
        }
        dp[i] = max(dp[i],take);
        }
        return dp[n];
    }
};