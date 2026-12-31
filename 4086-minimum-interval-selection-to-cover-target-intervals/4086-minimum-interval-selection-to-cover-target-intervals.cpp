class Solution {
public:
    int minSelection(vector<vector<int>>& a, vector<vector<int>>& t) {
        int n = a.size();
        int m = t.size();

        sort(a.begin(),a.end());
        sort(t.begin(),t.end());
        vector<vector<int>>merge_t;

        int start = t[0][0];
        int end = t[0][1];

        for(int i = 1;i<m;i++) {
            if(t[i][0]<=end) {
                end = max(t[i][1],end);
            }
            else {
                merge_t.push_back({start,end});
                start = t[i][0];
                end = t[i][1];
            }
        }
        merge_t.push_back({start,end});
        int j = 0;
        int l = -1 , r = -1;
        int count = 0;
        for(int i = 0;i<merge_t.size();i++) {
            int left = merge_t[i][0];
            int right = merge_t[i][1];
            if(r>=right) continue;
            if(r>=left) {
                l = r;
            }
            else {
                l = left;
            }
            while(j<n&&l>=a[j][0]) {
                r = max(r,a[j][1]);
                j++;
            }
            if(r<left) return -1;
            count++;
            while(r<right) {
                int maxi = r;
                while(j<n&&r>=a[j][0]) {
                    maxi = max(maxi,a[j][1]);
                    j++;
                }
                if(maxi<=r) return -1;
                r = maxi;
                count++;
            }
        }
        return count;

    }
};