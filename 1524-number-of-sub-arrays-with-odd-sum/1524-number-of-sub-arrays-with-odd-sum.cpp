class Solution {
public:
    using ll = long long;
    int numOfSubarrays(vector<int>& arr) {
        int MOD = 1e9+7;
        ll even = 0 , odd = 0 , ans = 0;
        for(auto &x:arr) {
            ll neweven , newodd;
             if(x&1) {
                newodd = even + 1;
                neweven = odd;
             }
             else {
                newodd = odd;
                neweven = even + 1;
             }

             even = neweven;
             odd = newodd;

             ans = (ans+odd)%MOD;
        }
        return ans;
    }
};