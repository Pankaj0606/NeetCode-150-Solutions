#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};
        sort(intervals.begin(), intervals.end(),
            [](const vector<int>& a, const vector<int>& b){ return a[0] < b[0]; });
        int idx = 0; // last merged interval index
        for (size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i][0] <= intervals[idx][1]) {
                intervals[idx][1] = max(intervals[idx][1], intervals[i][1]);
            } else {
                ++idx;
                intervals[idx] = intervals[i];
            }
        }
        intervals.resize(idx + 1);
        return intervals;
    }
};
