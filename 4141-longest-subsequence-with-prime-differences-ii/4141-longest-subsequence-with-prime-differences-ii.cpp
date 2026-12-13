class Solution {
public:

    /*
    use sieve of erastheothises to calculate pre computed primes
    make new vector of the abs consecutive difference 
    and then use take or skip dp method to calculate longest subsequence array such that choosen value is prime

    condn skip, take
    int ans = 0;
    take if(isprime(nums[i])) {

      take = 1 + solve(i+1,primes,nums);
    }
    skip = solve(i+1,prime,nums);

    return dp[i] = max(skip,take);

    */
    vector<int>countprimes(int n) {
        vector<int>store(n,1);
        store[0] = 0;
        store[1] = 0;
        for(int i = 2;i<n;i++) {
            if(store[i]==1) {
                for(int j = 2*i;j<n;j += i) {
                    store[j] = 0;
                }
            }
        }
        return store;
    }
    int longestGoodSubsequence(vector<int>& nums) {
         int n = nums.size();

        int maxi = *max_element(nums.begin(), nums.end());

        vector<int> check = countprimes(maxi + 1);

        vector<int> dp(n, 1);
        int cnt = 1;

        for(int i = 0;i<n;i++) {
            for(int j = 0;j<i;j++) {
                int diff = abs(nums[j]-nums[i]);
                if(check[diff]) dp[i] = max(dp[i],dp[j]+1);
            }
            cnt = max(cnt,dp[i]);
        }
        return cnt;
        
    }
};