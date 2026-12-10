#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        if (intervals.empty()) return true;
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
            return a[0] < b[0];
        });
        for (size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i-1][1] > intervals[i][0])
                return false; // overlap detected
        }
        return true;
    }
};
