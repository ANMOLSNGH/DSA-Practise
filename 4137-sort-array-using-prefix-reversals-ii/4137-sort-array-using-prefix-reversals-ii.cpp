class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {    

        int n = nums.size();

        // Destination
        vector<int> target(n);
        iota(target.begin(), target.end(), 0);

        // Min heap
        using P = pair<int,vector<int>>;
        priority_queue<P,vector<P>,greater<P>> pq;

        // Minimum cost to reach each arrangement
        map<vector<int>,int> dist;

        dist[nums] = 0;
        pq.push({0,nums});

        while(!pq.empty()) {

            auto [currCost,curr] = pq.top();
            pq.pop();

            // Ignore outdated entries
            if(currCost > dist[curr]) continue;

            // Destination reached
            if(curr == target) return currCost;

            // Generate all neighbours
            for(int i = 0; i < pre.size(); i++) {

                vector<int> next = curr;

                reverse(next.begin(), next.begin() + pre[i]);

                int newCost = currCost + cost[i];

                // Relaxation
                if(!dist.count(next) || newCost < dist[next]) {

                    dist[next] = newCost;
                    pq.push({newCost,next});
                }
            }
        }

        return -1;
    }
};
