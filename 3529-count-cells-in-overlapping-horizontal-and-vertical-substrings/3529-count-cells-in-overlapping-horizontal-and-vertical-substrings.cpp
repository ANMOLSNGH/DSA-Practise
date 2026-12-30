class Solution {
public:
    typedef long long ll;
    ll mod1 = 1e9 + 7;
    ll mod2 = 1e9 + 9;
    ll base1 = 31;
    ll base2 = 131;

    vector<bool> solvekro(string &nums, string &pattern) {
        int n = nums.size();
        int m = pattern.size();
        vector<bool> result(n, false);
        if (m > n) return result;

        ll pow1 = 1, pow2 = 1;
        ll patt1 = 0, patt2 = 0; 
        ll win1 = 0, win2 = 0;   

        for (int i = 0; i < m; i++) {
            int t = nums[i] - 'a' + 1;
            int p = pattern[i] - 'a' + 1;

            win1 = (win1 * base1 + t) % mod1;
            win2 = (win2 * base2 + t) % mod2;
            patt1 = (patt1 * base1 + p) % mod1;
            patt2 = (patt2 * base2 + p) % mod2;

            if (i > 0) {
                pow1 = (pow1 * base1) % mod1;
                pow2 = (pow2 * base2) % mod2;
            }
        }

        vector<int> diff(n + 1, 0);
        if (win1 == patt1 && win2 == patt2) {
            diff[0] += 1;
            diff[m] -= 1;
        }

        for (int i = 1; i <= n - m; i++) {
            int old_c = nums[i - 1] - 'a' + 1;
            int new_c = nums[i + m - 1] - 'a' + 1; 
            win1 = (win1 - old_c * pow1 % mod1 + mod1) % mod1;
            win1 = (win1 * base1 + new_c) % mod1;
            win2 = (win2 - old_c * pow2 % mod2 + mod2) % mod2;
            win2 = (win2 * base2 + new_c) % mod2;

            if (win1 == patt1 && win2 == patt2) {
                diff[i] += 1;
                diff[i + m] -= 1; 
            }
        }

        int count = 0;
        for (int i = 0; i < n; i++) {
            count += diff[i];
            if (count > 0) result[i] = true;
        }
        return result;
    }

    int countCells(vector<vector<char>>& grid, string pattern) {
        int n = grid.size(), m = grid[0].size();
        int N = n * m;
        string horizontal, vertical;
        horizontal.reserve(N); 
        vertical.reserve(N);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                horizontal += grid[i][j];
            }
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                vertical += grid[j][i];
            }
        }

        vector<bool> h = solvekro(horizontal, pattern);
        vector<bool> v = solvekro(vertical, pattern);

        int cnt = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (h[i * m + j] && v[j * n + i]) cnt++;
            }
        }
        return cnt;
    }
};