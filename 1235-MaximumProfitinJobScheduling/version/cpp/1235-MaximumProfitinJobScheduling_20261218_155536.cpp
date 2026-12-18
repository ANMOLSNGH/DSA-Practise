// Last updated: 12/18/2026, 3:55:36 PM
1class Solution {
2public:
3    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
4        int n = profit.size();
5        vector<vector<int>>combined(n,vector<int>(3));
6        for(int i = 0;i<n;i++) {
7            combined[i][0] = startTime[i];
8            combined[i][1] = endTime[i];
9            combined[i][2] = profit[i];
10        }
11
12       sort(combined.begin(), combined.end(), [&](vector<int>& a, vector<int>& b) {
13    return a[1] < b[1];
14});
15
16        vector<int>dp(n+1);
17        dp[0] = 0;
18        for(int i = 1;i<=n;i++) {
19            // skip;
20            dp[i] = dp[i-1];
21            int j = i-1;
22            while(j>=0&&combined[i-1][0]<combined[j][1]) j--;
23            int take = combined[i-1][2];
24            if(j>=0) {
25                take += dp[j+1];
26            }
27            dp[i] = max(dp[i],take);
28        }
29        return dp[n];
30    }
31};