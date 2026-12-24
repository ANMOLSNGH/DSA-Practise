class Solution {
public:
    using ll = long long;
    long long extremumRatioSum(vector<int>& nums) {
        int n = nums.size();
        vector<int> l(n), r(n);
        stack<int> st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[i] < nums[st.top()]) st.pop();
            l[i] = st.empty() ? 0 : st.top() + 1;
            st.push(i);
        }
        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[i] < nums[st.top()]) st.pop();
            r[i] = st.empty() ? n - 1 : st.top() - 1;
            st.push(i);
        }

        int colms = 32 - __builtin_clz(n);
        vector<vector<int>> stmax(colms, vector<int>(n));

        for (int i = 0; i < n; i++) stmax[0][i] = nums[i];
        for (int k = 1; k < colms; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                stmax[k][i] = max(stmax[k - 1][i], stmax[k - 1][i + (1 << (k - 1))]);
            }
        }

        auto queryMaxi = [&](int l, int r) {
            int k = 31 - __builtin_clz(r - l + 1);
            return max(stmax[k][l], stmax[k][r - (1 << k) + 1]);
        };

        ll ans = 0;

        for (int i = 0; i < n; i++) {
            int mn = nums[i];
            int maxi = queryMaxi(l[i], r[i]);
            ll totalsub = 1LL * (i - l[i] + 1) * (r[i] - i + 1);
            ans += totalsub;

            for (int v = 2 * mn; v <= maxi; v += mn) {
                int l0 = l[i], h0 = i, lb = i;
                while (l0 <= h0) {
                    int mid = l0 + (h0 - l0) / 2;
                    if (queryMaxi(mid, i) < v) {
                        lb = mid;
                        h0 = mid - 1;
                    } else {
                        l0 = mid + 1;
                    }
                }
                l0 = i, h0 = r[i];
                int rb = i;
                while (l0 <= h0) {
                    int mid = l0 + (h0 - l0) / 2;
                    if (queryMaxi(i, mid) < v) {
                        rb = mid;
                        l0 = mid + 1;
                    } else {
                        h0 = mid - 1;
                    }
                }
                ll badsub = 1LL * (i - lb + 1) * (rb - i + 1);
                ans += (totalsub - badsub);
            }
        }
        return ans;
    }
};