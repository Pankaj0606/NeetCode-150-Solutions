#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        int n = points.size();
        if (k >= n) return points;
        // Use nth_element to partition around the k‑th smallest distance
        auto dist = [&](const vector<int>& p){ return 1LL * p[0] * p[0] + 1LL * p[1] * p[1]; };
        nth_element(points.begin(), points.begin() + k, points.end(),
            [&](const vector<int>& a, const vector<int>& b){ return dist(a) < dist(b); });
        // The first k elements are the answer (any order)
        return vector<vector<int>>(points.begin(), points.begin() + k);
    }
};
