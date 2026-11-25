#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    const vector<string> mapping = {"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        return backtrack(digits, 0, "");
    }
private:
    vector<string> backtrack(const string& digits, int idx, const string& path) {
        if (idx == (int)digits.size()) return {path};
        vector<string> res;
        const string& letters = mapping[digits[idx] - '2'];
        for (char c : letters) {
            vector<string> sub = backtrack(digits, idx + 1, path + c); // creates new string each call
            res.insert(res.end(), sub.begin(), sub.end());
        }
        return res;
    }
};
