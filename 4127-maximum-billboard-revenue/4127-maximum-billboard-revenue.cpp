/*
revenue from adjacent or greatest diff between 2 node 
norma;l recur if super power is not there


bool isused = false;
skip = solve(i+1,revenue,position);
take = 0;
if(prev==-1||dp[i-1]==taken&&position[i]-prev>=gap) take = nums[i] + solve(i+1,revenue,position,i);

ans = max(take,skip);

*/
class Solution {
public:
    typedef long long ll;   
    long long maxRevenue(vector<int>& position, vector<int>& revenue, int gap, int boost) {
        int n = position.size();
        vector<ll>pref(n,0),suff(n,0);
        int p = -1;
        
        for(int i = 0;i<n;i++) {
            while(p+1<n&&(ll)position[i]-position[p+1]>=gap) p++;
            ll take = revenue[i] + (p>=0?pref[p]:0);
            ll skip = i-1>=0?pref[i-1]:0;
            pref[i] = max(take,skip);
        }
        
        int q = n;
        for(int i = n-1;i>=0;i--) {
           while(q-1>i&&(ll)position[q-1]-position[i]>=gap) q--;
           ll take = revenue[i] + (q<n?suff[q]:0);
           ll skip = i+1<n?suff[i+1]:0;
           suff[i] = max(skip,take);
        }

        int l = -1;
        int r = 0;
        ll ans = pref[n-1];

        for(int i = 0;i<n;i++) {
            while(l+1<n&&(ll)position[i]-position[l+1]>=2*gap) l++;
            if(r<=i) r = i+1;
            while(r<n&&(ll)position[r]-position[i]<2*gap) r++;
            ll leftPrev = l>=0?pref[l]: 0;
            ll rightSuff = r<n?suff[r]:0;
            ans = max(ans,leftPrev + rightSuff + 1LL*boost*revenue[i]);
        }
        return ans;
    }
};