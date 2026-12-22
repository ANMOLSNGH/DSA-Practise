#include <vector>
#include <numeric>

using namespace std;

class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        
        // Base case: for index 0, every value from 1 to nums[0] has 1 way.
        // Index v directly represents value v (index 0 is unused).
        vector<long long> prev(nums[0] + 1, 1);
        prev[0] = 0;

        for (size_t i = 1; i < nums.size(); ++i) {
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

        return static_cast<int>(ans);
    }
};