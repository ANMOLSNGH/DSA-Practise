class DSU {
public:
    vector<int> parent, rank;

    DSU(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while(x != parent[x]) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unioni(int x, int y) {
        int parent_x = find(x);
        int parent_y = find(y);

        if(parent_x == parent_y) return false;

        if(rank[parent_y] > rank[parent_x]) {
            swap(parent_x, parent_y);
        }
        else if(rank[parent_y] == rank[parent_x]) {
            rank[parent_x]++;
        }

        parent[parent_y] = parent_x;
        return true;
    }
};

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        if(n == 0) return 0;

        int cost = 0;
        
        unordered_map<int,int> mp;
        int id = 0;

        for(int x : nums) {
            if(!mp.count(x)) {
                mp[x] = id++;
            }
        }
        DSU dsu(id);
        int j = n - 1;

        for(int i = 0; i < n/2; i++) {
            cost += dsu.unioni(mp[nums[i]], mp[nums[j]]);
            j--;
        }

        return cost;
    }
};