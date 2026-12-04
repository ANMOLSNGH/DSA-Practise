// Last updated: 12/4/2026, 6:47:17 PM
1class Solution {
2public:
3    class DSU {
4        vector<int> parent, rank;
5    public:
6        DSU(int n) : parent(n), rank(n, 0) {
7            iota(parent.begin(), parent.end(), 0);
8        }
9
10        int find(int x) {
11            while (x != parent[x]) {
12                parent[x] = parent[parent[x]];
13                x = parent[x];
14            }
15            return x;
16        }
17
18        void unite(int x, int y) {
19            x = find(x);
20            y = find(y);
21            if (x == y) return;
22
23            if (rank[x] < rank[y]) swap(x, y);
24            parent[y] = x;
25            if (rank[x] == rank[y]) rank[x]++;
26        }
27    };
28
29    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
30        int n = s.size();
31        DSU dsu(n);
32
33        for (const auto& p : pairs) {
34            dsu.unite(p[0], p[1]);
35        }
36
37        unordered_map<int, vector<int>> mpp;
38        for (int i = 0; i < n; i++) {
39            mpp[dsu.find(i)].push_back(i);
40        }
41
42        for (auto& [root, indices] : mpp) {
43            string temp;
44            temp.reserve(indices.size());
45            for (int i : indices) temp += s[i];
46
47            sort(temp.begin(), temp.end());
48            int k = 0;
49            for (int i : indices) s[i] = temp[k++];
50        }
51        return s;
52    }
53};