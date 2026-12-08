class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long>pref(n);
        pref[0] = nums[0];
        for(int i = 1;i<n;i++) {
            pref[i] = pref[i-1] + nums[i];
        }
        long long ans = 1e9;
        int indx = 0;
        for(int i = 0;i<n;i++) {
            long long avgLeft = pref[i]/(i+1);
            long long avgRight = n-i-1>0?(pref[n-1]-pref[i])/(n-i-1):0;
            long long diff = abs(avgLeft-avgRight);
            if(ans>diff) {
                ans = diff;
                indx = i;
            }
        }
        return indx;
    }
};