#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        if (groupSize == 1) return true;
        if (hand.size() % groupSize != 0) return false;
        sort(hand.begin(), hand.end());
        unordered_map<int,int> need; // how many groups expect this value next
        for (int v : hand) {
            if (need[v] > 0) {
                // extend an existing group
                --need[v];
                ++need[v + 1];
            } else {
                // start a new group of length groupSize
                for (int i = 1; i < groupSize; ++i) {
                    ++need[v + i];
                }
            }
        }
        // if any need remains >0, groups were incomplete
        for (auto &p : need) if (p.second != 0) return false;
        return true;
    }
};
