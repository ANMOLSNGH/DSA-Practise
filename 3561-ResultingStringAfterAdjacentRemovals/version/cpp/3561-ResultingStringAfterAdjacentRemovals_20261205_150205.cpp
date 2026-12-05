// Last updated: 12/5/2026, 3:02:05 PM
1class Solution {
2public:
3    string resultingString(string s) {
4        string st;
5        for(char c:s) {
6            if(!st.empty()) {
7                char t = st.back();
8                int d = abs(t-c);
9                if(d==1||d==25) {
10                    st.pop_back();
11                    continue;
12                }
13            }
14            st.push_back(c);
15        }
16        return st;
17    }
18};