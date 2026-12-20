#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> partitionLabels(string s) {
        vector<int> answer;
        vector<int> current;
        backtrack(s, 0, current, answer);
        // The brute‑force may find many valid partitions; we return the first one found.
        return answer;
    }
private:
    // Helper to compute last occurrence of a character by scanning the whole string (O(n)).
    int lastPos(const string &s, char c) {
        for (int i = (int)s.size() - 1; i >= 0; --i) {
            if (s[i] == c) return i;
        }
        return -1;
    }

    // Recursive back‑tracking trying every possible cut.
    void backtrack(const string &s, int idx, vector<int> cur, vector<int> &res) {
        if (!res.empty()) return; // stop after first valid partition (for demo).
        if (idx == (int)s.size()) {
            res = cur; // store the partition sizes.
            return;
        }
        unordered_set<char> seen;
        int maxLast = -1;
        for (int i = idx; i < (int)s.size(); ++i) {
            char ch = s[i];
            seen.insert(ch);
            maxLast = max(maxLast, lastPos(s, ch));
            // If current index reaches the farthest last occurrence of any seen char, we can cut here.
            if (i == maxLast) {
                cur.push_back(i - idx + 1);
                backtrack(s, i + 1, cur, res);
                cur.pop_back();
            }
        }
    }
};
