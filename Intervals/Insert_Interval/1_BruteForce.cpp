#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        // 1. Append the new interval
        intervals.push_back(newInterval);
        // 2. Sort by start time
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
            return a[0] < b[0];
        });
        // 3. Merge
        vector<vector<int>> merged;
        for (const auto& it : intervals) {
            if (merged.empty() || merged.back()[1] < it[0]) {
                merged.push_back(it);
            } else {
                merged.back()[1] = max(merged.back()[1], it[1]);
            }
        }
        return merged;
    }
};
