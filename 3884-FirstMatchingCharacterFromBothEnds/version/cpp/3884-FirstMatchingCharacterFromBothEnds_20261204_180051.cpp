// Last updated: 12/4/2026, 6:00:51 PM
1class Solution {
2public:
3    int firstMatchingIndex(string s) {
4        int n = s.size();
5        int i = 0;
6        int j = n-1;
7        while(i<=j) {
8            if(s[i]==s[j]) {
9                return i;
10            }
11            i++;
12            j--;
13        }
14        return -1;
15    }
16};