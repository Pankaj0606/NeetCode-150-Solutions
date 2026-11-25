#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    const vector<string> mapping = {"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> ans = {""};
        for (char d : digits) {
            const string& letters = mapping[d - '2'];
            vector<string> next;
            next.reserve(ans.size() * letters.size());
            for (const string& prefix : ans) {
                for (char c : letters) {
                    next.push_back(prefix + c);
                }
            }
            ans.swap(next);
        }
        return ans;
    }
};
