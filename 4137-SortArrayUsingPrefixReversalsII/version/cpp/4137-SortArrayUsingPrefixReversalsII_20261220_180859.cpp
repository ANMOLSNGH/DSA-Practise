// Last updated: 12/20/2026, 6:08:59 PM
1class Solution {
2public:
3    using P = pair<int, vector<int>>;
4
5    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
6        vector<int> target = nums;
7        sort(target.begin(), target.end());
8
9        priority_queue<P, vector<P>, greater<P>> pq;
10        map<vector<int>, int> dist;
11
12        pq.push({0, nums});
13        dist[nums] = 0;
14
15        while (!pq.empty()) {
16            auto [currCost, curr] = pq.top();
17            pq.pop();
18
19            if (currCost > dist[curr]) continue;
20            if (curr == target) return currCost;
21
22            for (int i = 0; i < (int)pre.size(); i++) {
23                vector<int> next = curr;
24                reverse(next.begin(), next.begin() + pre[i]);
25                int newCost = currCost + cost[i];
26
27                if (!dist.count(next) || newCost < dist[next]) {
28                    dist[next] = newCost;
29                    pq.push({newCost, next});
30                }
31            }
32        }
33        return -1;
34    }
35};