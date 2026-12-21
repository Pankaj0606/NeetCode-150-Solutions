#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkValidString(string s) {
        return dfs(s, 0, 0);
    }
private:
    bool dfs(const string& s, int idx, int open) {
        if (open < 0) return false;               // too many ')'
        if (idx == (int)s.size()) return open == 0; // all chars processed
        char c = s[idx];
        if (c == '(') return dfs(s, idx + 1, open + 1);
        if (c == ')') return dfs(s, idx + 1, open - 1);
        // c == '*': try three possibilities
        return dfs(s, idx + 1, open) ||          // treat as empty
               dfs(s, idx + 1, open + 1) ||      // treat as '('
               dfs(s, idx + 1, open - 1);        // treat as ')'
    }
};
