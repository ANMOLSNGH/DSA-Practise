
class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        
        vector<long long> prev(nums[0] + 1, 1);
        prev[0] = 0;

        for (int i = 1; i < nums.size(); ++i) {
            int limit = nums[i];
            int prev_limit = prev.size() - 1;
            vector<long long> curr(limit + 1, 0);

            for (int v = 1; v <= limit; ++v) {
                long long ways = 0;

                if (v - 1 >= 1 && v - 1 <= prev_limit) {
                    ways += prev[v - 1];
                }
                if (v <= prev_limit) {
                    ways += prev[v];
                }
                if (v + 1 <= prev_limit) {
                    ways += prev[v + 1];
                }

                curr[v] = ways % MOD;
            }

            prev = move(curr);
        }

        long long ans = 0;
        for (long long ways : prev) {
            ans = (ans + ways) % MOD;
        }

        return (int)ans;
    }
};