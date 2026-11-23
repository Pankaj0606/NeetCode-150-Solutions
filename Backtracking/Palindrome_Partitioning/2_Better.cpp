#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = s.size();
        // dp[i][j] = true if s[i..j] is palindrome
        vector<vector<bool>> dp(n, vector<bool>(n, false));
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                if (s[i] == s[j] && (j - i < 2 || dp[i + 1][j - 1]))
                    dp[i][j] = true;
            }
        }
        vector<vector<string>> res;
        vector<string> path;
        backtrack(s, 0, dp, path, res);
        return res;
    }
private:
    void backtrack(const string& s, int start,
                   const vector<vector<bool>>& dp,
                   vector<string>& path,
                   vector<vector<string>>& res) {
        int n = s.size();
        if (start == n) {
            res.push_back(path);
            return;
        }
        for (int end = start; end < n; ++end) {
            if (dp[start][end]) {
                path.push_back(s.substr(start, end - start + 1));
                backtrack(s, end + 1, dp, path, res);
                path.pop_back();
            }
        }
    }
};
