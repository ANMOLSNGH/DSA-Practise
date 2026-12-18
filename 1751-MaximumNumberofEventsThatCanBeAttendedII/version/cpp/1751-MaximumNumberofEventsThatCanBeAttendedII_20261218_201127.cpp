// Last updated: 12/18/2026, 8:11:27 PM
1class Solution {
2public:
3    int maxValue(vector<vector<int>>& events, int k) {
4        int n = events.size();
5
6        // Sort according to end time
7        sort(events.begin(), events.end(),
8            [](const vector<int>& a, const vector<int>& b) {
9                return a[1] < b[1];
10            });
11
12        vector<int> prev(n+1, 0), curr(n+1, 0);
13        vector<int> indx(n+1, 0);
14
15        // Precompute compatible event indices
16        for(int i = 1; i <= n; i++) {
17            indx[i] = lower_bound(
18                events.begin(), events.begin() + i - 1,
19                events[i-1][0],
20                [](const vector<int>& a, int start) {
21                    return a[1] < start;
22                }
23            ) - events.begin();
24        }
25
26        for(int j = 1; j <= k; j++) {
27            for(int i = 1; i <= n; i++) {
28
29                // Skip
30                int skip = curr[i-1];
31
32                // Take
33                int take = events[i-1][2] + prev[indx[i]];
34
35                // Update
36                curr[i] = max(skip, take);
37            }
38
39            swap(prev, curr);
40        }
41
42        return prev[n];
43    }
44};