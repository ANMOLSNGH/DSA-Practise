// Last updated: 12/16/2026, 10:23:32 PM
1class Solution {
2public:
3    int longestSubarray(vector<int>& nums) {
4        int n = nums.size();
5        vector<int>pref(n);
6        vector<int>suff(n);
7        pref[0] = 1;
8        int ans = 1;
9        for(int i = 1;i<n;i++) {
10            if(nums[i]>=nums[i-1]) pref[i] = 1+ pref[i-1];
11            else pref[i] = 1;
12            ans = max(ans,pref[i]);
13        }
14        suff[n-1] = 1;
15        for(int j = n-2;j>=0;j--) {
16            if(nums[j]<=nums[j+1]) suff[j] = 1 + suff[j+1];
17            else suff[j] = 1;
18        }
19    
20
21        for(int i = 0;i<n;i++) {
22            if(i>0) ans  = max(ans,pref[i-1]+1);
23            if(i+1<n) ans = max(ans,suff[i+1]+1);
24            if(i>0&&i<n-1&&nums[i+1]>=nums[i-1]) ans = max(ans,pref[i-1]+suff[i+1]+1);
25        } 
26        return ans;
27    }
28};