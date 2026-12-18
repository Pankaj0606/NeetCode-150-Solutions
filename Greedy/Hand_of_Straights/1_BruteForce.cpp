#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        if (groupSize == 1) return true;
        if (hand.size() % groupSize != 0) return false;
        sort(hand.begin(), hand.end());
        unordered_map<int,int> freq;
        for (int v: hand) ++freq[v];
        // Helper recursive lambda
        function<bool()> dfs = [&]() -> bool {
            if (freq.empty()) return true; // all used
            // find smallest key
            int start = INT_MAX;
            for (auto &p : freq) start = min(start, p.first);
            int cnt = freq[start];
            // try to build cnt groups starting at start
            for (int i = 0; i < groupSize; ++i) {
                int val = start + i;
                if (!freq.count(val) || freq[val] < cnt) return false;
                freq[val] -= cnt;
                if (freq[val] == 0) freq.erase(val);
            }
            return dfs();
        };
        return dfs();
    }
};
