#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        // Sort by end time (earliest finishing first)
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
            return a[1] < b[1];
        });
        int removals = 0;
        int prevEnd = intervals[0][1];
        for (size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i][0] >= prevEnd) {
                prevEnd = intervals[i][1]; // keep it
            } else {
                ++removals; // overlap, discard current interval
            }
        }
        return removals;
    }
};
