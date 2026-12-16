class Solution {
public:
    using ll = long long;
    long long maximumTotalDamage(vector<int>& power) {
        int n = power.size();
        unordered_map<int,int>mpp;
        for(auto num : power) {
            mpp[num]++;
        }
        set<int>st;
        for(auto num : power) st.insert(num);
        power.clear();
        for(auto it:st) {
            power.push_back(it);
        }
        vector<ll>dp(power.size()+1);
        dp[0] = 0;
        for(int i = 1;i<=power.size();i++) {
           // skip
           dp[i] = dp[i-1];
           // take condn
           int j = i - 2;
           while(j>=0&&power[i-1]-power[j]<=2) j--;
           ll take = 1ll*mpp[power[i-1]]*power[i-1];
           if(j>=0) take += dp[j+1];
           dp[i] = max(dp[i],take);
        }
        return dp.back();
    }
};