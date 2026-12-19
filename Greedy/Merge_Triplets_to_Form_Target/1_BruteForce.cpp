#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool mergeTriplets(vector<vector<int>>& triplets, vector<int>& target) {
        int n = triplets.size();
        int total = 1 << n; // all subsets
        for (int mask = 0; mask < total; ++mask) {
            vector<int> cur = {0, 0, 0};
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) {
                    cur[0] = max(cur[0], triplets[i][0]);
                    cur[1] = max(cur[1], triplets[i][1]);
                    cur[2] = max(cur[2], triplets[i][2]);
                }
            }
            if (cur == target) return true;
        }
        return false;
    }
};
