class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        vector<int> pref(n), suff(n);
        
        pref[0] = nums[0];
        for (int i = 1; i < n; i++) {
            pref[i] = (pref[i - 1] == 0) ? nums[i] : pref[i - 1] * nums[i];
        }
        
        suff[n - 1] = nums[n - 1];
        for (int j = n - 2; j >= 0; j--) {
            suff[j] = (suff[j + 1] == 0) ? nums[j] : suff[j + 1] * nums[j];
        }

        int ans = INT_MIN;
        for (int i = 0; i < n; i++) {
            ans = max({ans, pref[i], suff[i]});
        }
        
        return ans;
    }
};