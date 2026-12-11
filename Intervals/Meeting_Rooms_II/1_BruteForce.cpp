#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        int n = intervals.size();
        int rooms = 0;
        for (int i = 0; i < n; ++i) {
            int overlap = 0;
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                if (intervals[j][0] < intervals[i][1] && intervals[j][1] > intervals[i][0])
                    ++overlap;
            }
            rooms = max(rooms, overlap + 1);
        }
        return rooms;
    }
};
