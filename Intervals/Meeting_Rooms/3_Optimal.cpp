#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // The optimal solution is identical to the "better" one: sort + linear scan.
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        if (intervals.size() <= 1) return true;
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b){
            return a[0] < b[0];
        });
        int prevEnd = intervals[0][1];
        for (size_t i = 1; i < intervals.size(); ++i) {
            if (prevEnd > intervals[i][0])
                return false;
            prevEnd = intervals[i][1];
        }
        return true;
    }
};
