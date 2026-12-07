#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};
        bool changed = true;
        while (changed) {
            changed = false;
            for (size_t i = 0; i < intervals.size(); ++i) {
                for (size_t j = i + 1; j < intervals.size(); ++j) {
                    if (max(intervals[i][0], intervals[j][0]) <= min(intervals[i][1], intervals[j][1])) {
                        intervals[i][0] = min(intervals[i][0], intervals[j][0]);
                        intervals[i][1] = max(intervals[i][1], intervals[j][1]);
                        intervals.erase(intervals.begin() + j);
                        changed = true;
                        break;
                    }
                }
                if (changed) break;
            }
        }
        return intervals;
    }
};
