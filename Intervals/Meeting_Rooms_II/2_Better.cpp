#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        vector<int> starts, ends;
        for (auto &iv : intervals) {
            starts.push_back(iv[0]);
            ends.push_back(iv[1]);
        }
        sort(starts.begin(), starts.end());
        sort(ends.begin(), ends.end());
        int rooms = 0, endPtr = 0;
        for (int i = 0; i < (int)starts.size(); ++i) {
            if (starts[i] < ends[endPtr]) {
                ++rooms;
            } else {
                ++endPtr;
            }
        }
        return rooms;
    }
};
