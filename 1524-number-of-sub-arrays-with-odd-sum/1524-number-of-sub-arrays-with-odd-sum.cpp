class Solution {
public:
/*
o + e = o
e + o = e


*/
    const int MOD = 1e9+7;
    using ll = long long;
    int numOfSubarrays(vector<int>& arr) {
        ll odd = 0,even = 0,ans = 0;
        for(int x: arr) {
            if(x&1) {
                ll newodd = even + 1;
                ll neweven = odd;
                odd = newodd;
                even = neweven;
            }
            else even = even + 1;

            ans = (ans+odd)%MOD;
        }
        return (int) ans;
    }
};