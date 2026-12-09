// Last updated: 12/9/2026, 5:20:12 PM
1class Solution {
2public:
3    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
4        bool can[128][128] = {};
5        for (auto& m : mappings) {
6            can[m[0]][m[1]] = true;
7        }
8        int n = s.size(), m = sub.size();
9        for (int i = 0; i <= n - m; ++i) {
10            bool ok = true;
11            for (int j = 0; j < m; ++j) {
12                char a = sub[j], b = s[i + j];
13                if (a != b && !can[a][b]) {
14                    ok = false;
15                    break;
16                }
17            }
18            if (ok) return true;
19        }
20        return false;
21    }
22};