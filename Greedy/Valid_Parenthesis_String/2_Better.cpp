#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkValidString(string s) {
        unordered_set<int> cur, nxt;
        cur.insert(0); // start with 0 open parentheses
        for (char c : s) {
            nxt.clear();
            for (int open : cur) {
                if (c == '(') {
                    nxt.insert(open + 1);
                } else if (c == ')') {
                    if (open > 0) nxt.insert(open - 1);
                } else { // '*'
                    // three choices
                    nxt.insert(open);               // empty
                    nxt.insert(open + 1);           // '('
                    if (open > 0) nxt.insert(open - 1); // ')'
                }
            }
            if (nxt.empty()) return false; // no feasible state
            cur.swap(nxt);
        }
        return cur.count(0);
    }
};
