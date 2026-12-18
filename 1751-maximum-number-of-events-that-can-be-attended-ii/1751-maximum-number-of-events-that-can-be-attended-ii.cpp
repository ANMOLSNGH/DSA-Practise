class Solution {
public:
    int maxValue(vector<vector<int>>& events, int k) {
        int n = events.size();

        // Sort according to end time
        sort(events.begin(), events.end(),
            [](const vector<int>& a, const vector<int>& b) {
                return a[1] < b[1];
            });

        vector<int> prev(n+1, 0), curr(n+1, 0);
        vector<int> indx(n+1, 0);

        // Precompute compatible event indices
        for(int i = 1; i <= n; i++) {
            indx[i] = lower_bound(
                events.begin(), events.begin() + i - 1,
                events[i-1][0],
                [](const vector<int>& a, int start) {
                    return a[1] < start;
                }
            ) - events.begin();
        }

        for(int j = 1; j <= k; j++) {
            for(int i = 1; i <= n; i++) {

                // Skip
                int skip = curr[i-1];

                // Take
                int take = events[i-1][2] + prev[indx[i]];

                // Update
                curr[i] = max(skip, take);
            }

            swap(prev, curr);
        }

        return prev[n];
    }
};