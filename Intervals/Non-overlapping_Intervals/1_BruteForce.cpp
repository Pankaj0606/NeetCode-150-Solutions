#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        int n = intervals.size();
        if (n == 0) return 0;
        int best = 0;
        // Enumerate all subsets via bitmask
        for (int mask = 0; mask < (1 << n); ++mask) {
            vector<vector<int>> chosen;
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) chosen.push_back(intervals[i]);
            }
            sort(chosen.begin(), chosen.end(), [](const vector<int>& a, const vector<int>& b){
                return a[0] < b[0];
            });
            bool ok = true;
            for (size_t i = 1; i < chosen.size() && ok; ++i) {
                if (chosen[i][0] < chosen[i-1][1]) ok = false;
            }
            if (ok) best = max(best, (int)chosen.size());
        }
        return n - best; // remove the rest
    }
};
