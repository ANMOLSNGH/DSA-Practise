// Last updated: 12/15/2026, 7:57:06 PM
1class Solution {
2public:
3    int maxProduct(vector<int>& nums) {
4        int n = nums.size();
5        vector<int> pref(n), suff(n);
6        
7        pref[0] = nums[0];
8        for (int i = 1; i < n; i++) {
9            pref[i] = (pref[i - 1] == 0) ? nums[i] : pref[i - 1] * nums[i];
10        }
11        
12        suff[n - 1] = nums[n - 1];
13        for (int j = n - 2; j >= 0; j--) {
14            suff[j] = (suff[j + 1] == 0) ? nums[j] : suff[j + 1] * nums[j];
15        }
16
17        int ans = INT_MIN;
18        for (int i = 0; i < n; i++) {
19            ans = max({ans, pref[i], suff[i]});
20        }
21        
22        return ans;
23    }
24};