// Last updated: 12/13/2026, 1:22:34 PM
1class Solution {
2public:
3
4    /*
5    use sieve of erastheothises to calculate pre computed primes
6    make new vector of the abs consecutive difference 
7    and then use take or skip dp method to calculate longest subsequence array such that choosen value is prime
8
9    condn skip, take
10    int ans = 0;
11    take if(isprime(nums[i])) {
12
13      take = 1 + solve(i+1,primes,nums);
14    }
15    skip = solve(i+1,prime,nums);
16
17    return dp[i] = max(skip,take);
18
19    */
20    vector<int>countprimes(int n) {
21        vector<int>store(n,1);
22        store[0] = 0;
23        store[1] = 0;
24        for(int i = 2;i<n;i++) {
25            if(store[i]==1) {
26                for(int j = 2*i;j<n;j += i) {
27                    store[j] = 0;
28                }
29            }
30        }
31        return store;
32    }
33    int longestGoodSubsequence(vector<int>& nums) {
34         int n = nums.size();
35
36        int maxi = *max_element(nums.begin(), nums.end());
37
38        vector<int> check = countprimes(maxi + 1);
39
40        vector<int> dp(n, 1);
41        int cnt = 1;
42
43        for(int i = 0;i<n;i++) {
44            for(int j = 0;j<i;j++) {
45                int diff = abs(nums[j]-nums[i]);
46                if(check[diff]) dp[i] = max(dp[i],dp[j]+1);
47            }
48            cnt = max(cnt,dp[i]);
49        }
50        return cnt;
51        
52    }
53};