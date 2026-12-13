#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals, vector<int>& queries) {
        vector<int> ans;
        for (int q : queries) {
            int best = INT_MAX;
            for (auto& iv : intervals) {
                if (iv[0] <= q && q <= iv[1]) {
                    best = min(best, iv[1] - iv[0] + 1);
                }
            }
            ans.push_back(best == INT_MAX ? -1 : best);
        }
        return ans;
    }
};
