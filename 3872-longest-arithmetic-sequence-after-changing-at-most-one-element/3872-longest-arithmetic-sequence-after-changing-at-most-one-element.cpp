class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if(n <= 3) return n;

        vector<int>pref(n);
        vector<int>suff(n);

        pref[0] = 1;
        pref[1] = 2;

        int d = nums[1] - nums[0];

        for(int i = 2;i<n;i++) {
            int diff = nums[i] - nums[i-1];
            if(diff==d) pref[i] = 1+pref[i-1];
            else pref[i] = 2;
            d = diff;
        }

        suff[n-1] = 1;
        suff[n-2] = 2;

        d = nums[n-2] - nums[n-1];

        for(int i = n-3;i>=0;i--) {
            int diff = nums[i] - nums[i+1];
            if(diff==d) suff[i] = suff[i+1] + 1;
            else suff[i] = 2;
            d = diff;
        }

        int ans = 0;

        for(int i = 0;i<n;i++) {
            if(i>0) ans = max(ans,pref[i-1]+1);
            if(i+1<n) ans = max(ans,suff[i+1]+1);

            if(i>0 && i+1<n) {
                if((nums[i+1]-nums[i-1])%2 != 0) continue;

                int d2 = (nums[i+1] - nums[i-1])/2;

                int d1 = (i>=2) ? nums[i-1]-nums[i-2] : d2;
                int d3 = (i+2<n) ? nums[i+2]-nums[i+1] : d2;

                if(d1==d2 && d2==d3)
                    ans = max(ans,pref[i-1]+suff[i+1]+1);

                else if(d1==d2)
                    ans = max(ans,pref[i-1]+2);

                else if(d2==d3)
                    ans = max(ans,suff[i+1]+2);
            }
        }

        return ans;
    }
};