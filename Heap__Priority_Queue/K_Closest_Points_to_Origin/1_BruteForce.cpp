#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        int n = points.size();
        if (k >= n) return points;
        vector<pair<long long,int>> distIdx; // (distance, original index)
        distIdx.reserve(n);
        for (int i = 0; i < n; ++i) {
            long long x = points[i][0];
            long long y = points[i][1];
            distIdx.emplace_back(x*x + y*y, i);
        }
        sort(distIdx.begin(), distIdx.end(), [](const auto& a, const auto& b){
            return a.first < b.first;
        });
        vector<vector<int>> ans;
        ans.reserve(k);
        for (int i = 0; i < k; ++i) {
            ans.push_back(points[distIdx[i].second]);
        }
        return ans;
    }
};
