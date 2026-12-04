class Solution {
public:
    class DSU {
        vector<int> parent, rank;
    public:
        DSU(int n) : parent(n), rank(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            while (x != parent[x]) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void unite(int x, int y) {
            x = find(x);
            y = find(y);
            if (x == y) return;

            if (rank[x] < rank[y]) swap(x, y);
            parent[y] = x;
            if (rank[x] == rank[y]) rank[x]++;
        }
    };

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> mpp;
        for (int i = 0; i < n; i++) {
            mpp[dsu.find(i)].push_back(i);
        }

        for (auto& [root, indices] : mpp) {
            string temp;
            temp.reserve(indices.size());
            for (int i : indices) temp += s[i];

            sort(temp.begin(), temp.end());
            int k = 0;
            for (int i : indices) s[i] = temp[k++];
        }
        return s;
    }
};