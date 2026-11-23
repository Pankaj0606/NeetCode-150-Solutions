#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = s.size();
        // Pre‑compute palindrome table in O(n²)
        vector<vector<char>> dp(n, vector<char>(n, 0));
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                dp[i][j] = (s[i] == s[j]) && (j - i < 2 || dp[i + 1][j - 1]);
            }
        }
        vector<vector<string>> ans;
        vector<string> cur;
        cur.reserve(n);
        dfs(s, 0, dp, cur, ans);
        return ans;
    }
private:
    void dfs(const string& s, int idx,
             const vector<vector<char>>& dp,
             vector<string>& cur,
             vector<vector<string>>& ans) {
        int n = s.size();
        if (idx == n) {
            ans.push_back(cur);
            return;
        }
        for (int end = idx; end < n; ++end) {
            if (dp[idx][end]) {
                cur.emplace_back(s.substr(idx, end - idx + 1));
                dfs(s, end + 1, dp, cur, ans);
                cur.pop_back();
            }
        }
    }
};
