#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    const vector<string> mapping = {"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> ans;
        string cur;
        dfs(0, digits, cur, ans);
        return ans;
    }
private:
    void dfs(int idx, const string& digits, string& cur, vector<string>& ans) {
        if (idx == (int)digits.size()) {
            ans.push_back(cur);
            return;
        }
        const string& letters = mapping[digits[idx] - '2'];
        for (char c : letters) {
            cur.push_back(c);
            dfs(idx + 1, digits, cur, ans);
            cur.pop_back(); // backtrack
        }
    }
};
