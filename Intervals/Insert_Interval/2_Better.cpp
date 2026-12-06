#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        // Find insertion point (first interval with start >= newInterval.start)
        auto it = lower_bound(intervals.begin(), intervals.end(), newInterval,
            [](const vector<int>& a, const vector<int>& b){ return a[0] < b[0]; });
        intervals.insert(it, newInterval); // O(n) shift but no sorting
        // Merge in one pass
        vector<vector<int>> merged;
        for (const auto& seg : intervals) {
            if (merged.empty() || merged.back()[1] < seg[0]) {
                merged.push_back(seg);
            } else {
                merged.back()[1] = max(merged.back()[1], seg[1]);
            }
        }
        return merged;
    }
};
