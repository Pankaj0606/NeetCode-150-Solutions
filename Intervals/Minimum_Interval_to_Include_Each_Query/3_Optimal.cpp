#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minInterval(vector<vector<int>>& intervals, vector<int>& queries) {
        // Identical to the "better" approach – this is already optimal (O((N+Q) log N)).
        int n = intervals.size();
        int m = queries.size();
        vector<pair<int,int>> qs(m);
        for (int i = 0; i < m; ++i) qs[i] = {queries[i], i};
        sort(qs.begin(), qs.end());
        sort(intervals.begin(), intervals.end());
        vector<int> ans(m, -1);
        using P = pair<int,int>; // {len, end}
        priority_queue<P, vector<P>, greater<P>> pq;
        int i = 0;
        for (auto [q, idx] : qs) {
            while (i < n && intervals[i][0] <= q) {
                int len = intervals[i][1] - intervals[i][0] + 1;
                pq.emplace(len, intervals[i][1]);
                ++i;
            }
            while (!pq.empty() && pq.top().second < q) pq.pop();
            if (!pq.empty()) ans[idx] = pq.top().first;
        }
        return ans;
    }
};
