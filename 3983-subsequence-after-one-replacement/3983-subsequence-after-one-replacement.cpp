class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = t.size();
        int m = s.size();
        if (m > n) return false;
        vector<int>pref(m+1,n),suff(m+1,-1);
        pref[0] = -1;
        int j = 1;
        for(int i = 0;i<n&&j<=m;i++) {
             if(s[j-1]==t[i]) {
                pref[j] = i;
                j++;
             }
        }
        j = m-1;
        suff[m] = n;
        for(int i = n-1;i>=0&&j>=0;i--) {
            if(s[j]==t[i]) {
                suff[j] = i;
                j--;
            }
        }

        for(int i = 0;i<m;i++) {
            int left = pref[i];
            int right = suff[i+1];
            if(right-left>=2) return true;
        }
        return false;
    }
};