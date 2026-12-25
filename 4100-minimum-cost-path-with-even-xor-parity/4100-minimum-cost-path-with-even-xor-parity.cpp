class Solution {
public:
   
    typedef long long ll;
     const ll INF = 1e18+7;
    int minActivationCost(vector<vector<int>>& edges, vector<int>& values) {
        int n  = values.size();
        vector<ll>mini(n,INF);
        ll ans = INF;
        for(auto &e:edges) {
            int u = e[0] , v = e[1];
            ll w = e[2];
            int u_bit = __builtin_parity(values[u]);
            int v_bit = __builtin_parity(values[v]);
            if(u_bit==v_bit) ans = min(ans,w);
            else {
                ll zero_ = (u_bit==0)?u:v;
                ans = min(ans,mini[zero_]+w);
                mini[zero_] = min(mini[zero_],w);
            }
        }
        return ans>=INF?-1:ans;
    }
};