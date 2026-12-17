class Solution {
public:
    int dp[1001][2][101];
    int n;
    int solve(int k,bool taken ,int indx,vector<int>&prices) {
        if(indx>=n) return 0;
        if(k==0) return 0;

        if(dp[indx][taken][k]!=-1) return dp[indx][taken][k];
        /* either take or skip at particular day if taken either u can sell on the next day 
        condn if u have bought any item u must sell before buying again
        so if taken and my taken = 1 then u can only sell or vice versa
        */
        int maxi_prof = INT_MIN;
        if(taken) {
            // either skip or take it
            int skip = solve(k,taken,indx+1,prices);
            int sell = prices[indx] + solve(k-1,taken^1,indx+1,prices);
            maxi_prof = max(skip,sell);
        }
        else {
            int take = -prices[indx] + solve(k,taken^1,indx+1,prices);
            int skip = solve(k,taken,indx+1,prices);
            maxi_prof = max(take,skip);
        }
        return dp[indx][taken][k] = maxi_prof;
    }
    int maxProfit(int k, vector<int>& prices) {
        memset(dp,-1,sizeof(dp));
        n = prices.size();
        int ans = solve(k,false,0,prices);
        return ans;
    }
};