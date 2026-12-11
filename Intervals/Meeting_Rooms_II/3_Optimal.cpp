#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        sort(intervals.begin(), intervals.end(),
            [](const vector<int>& a, const vector<int>& b){ return a[0] < b[0]; });
        priority_queue<int, vector<int>, greater<int>> heap;
        heap.push(intervals[0][1]);
        for (size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i][0] >= heap.top()) heap.pop();
            heap.push(intervals[i][1]);
        }
        return heap.size();
    }
};
