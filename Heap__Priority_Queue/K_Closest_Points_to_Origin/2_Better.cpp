#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        int n = points.size();
        if (k >= n) return points;
        // max‑heap where the largest distance is on top
        using Elem = pair<long long, vector<int>>; // (distance, point)
        auto cmp = [](const Elem& a, const Elem& b){ return a.first < b.first; }; // max‑heap
        priority_queue<Elem, vector<Elem>, decltype(cmp)> maxHeap(cmp);
        for (const auto& p : points) {
            long long d = 1LL * p[0] * p[0] + 1LL * p[1] * p[1];
            maxHeap.emplace(d, p);
            if ((int)maxHeap.size() > k) maxHeap.pop();
        }
        vector<vector<int>> ans;
        ans.reserve(k);
        while (!maxHeap.empty()) {
            ans.push_back(maxHeap.top().second);
            maxHeap.pop();
        }
        return ans; // order does not matter
    }
};
