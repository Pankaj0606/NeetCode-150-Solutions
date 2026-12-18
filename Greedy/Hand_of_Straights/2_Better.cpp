#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        if (groupSize == 1) return true;
        if (hand.size() % groupSize != 0) return false;
        sort(hand.begin(), hand.end());
        map<int,int> freq;
        for (int v : hand) ++freq[v];
        for (auto it = freq.begin(); it != freq.end(); ++it) {
            int start = it->first;
            int cnt = it->second;
            if (cnt == 0) continue;
            for (int i = 0; i < groupSize; ++i) {
                int val = start + i;
                if (freq[val] < cnt) return false;
                freq[val] -= cnt;
            }
        }
        return true;
    }
};
