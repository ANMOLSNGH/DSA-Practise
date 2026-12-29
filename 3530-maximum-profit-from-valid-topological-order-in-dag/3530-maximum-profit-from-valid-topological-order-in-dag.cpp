class Solution {
public: 
    vector<int>dp;
    int maxisolve(int mask,vector<int>&score,vector<vector<int>>&adj,vector<int>&indegree,int n) {
         if(mask==(1<<n)-1) return 0;
         if(dp[mask]!=-1) return dp[mask];
         int maxi = INT_MIN;
         for(int i = 0;i<n;i++) {
            if(mask&(1<<i)) continue;
            if((indegree[i]&mask)!=indegree[i]) continue;

            int posn = __builtin_popcount(mask) + 1;
            maxi = max(maxi,score[i]*posn+maxisolve(mask|(1<<i),score,adj,indegree,n));
         }
         return dp[mask] = maxi;
    }
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<vector<int>>adj(n);
        vector<int>indegree(n);
       dp.assign(1<<n,-1);
        for(auto &e:edges) {
            adj[e[0]].push_back(e[1]);
            indegree[e[1]] |= 1<<e[0];
        }
        return maxisolve(0,score,adj,indegree,n);
    }
};