// Last updated: 12/12/2026, 2:30:44 PM
1class Solution {
2public:
3/*
4o + e = o
5e + o = e
6
7
8*/
9    const int MOD = 1e9+7;
10    using ll = long long;
11    int numOfSubarrays(vector<int>& arr) {
12        ll odd = 0,even = 0,ans = 0;
13        for(int x: arr) {
14            if(x&1) {
15                ll newodd = even + 1;
16                ll neweven = odd;
17                odd = newodd;
18                even = neweven;
19            }
20            else even = even + 1;
21
22            ans = (ans+odd)%MOD;
23        }
24        return (int) ans;
25    }
26};