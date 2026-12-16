#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int jump(vector<int>& nums) {
        int n = nums.size();
        if (n <= 1) return 0;
        vector<bool> visited(n, false);
        queue<pair<int,int>> q; // {index, jumps so far}
        q.push({0,0});
        visited[0] = true;
        while (!q.empty()) {
            auto [idx, steps] = q.front();
            q.pop();
            int furthest = idx + nums[idx];
            if (furthest >= n-1) return steps + 1;
            for (int nxt = idx + 1; nxt <= furthest && nxt < n; ++nxt) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    q.push({nxt, steps + 1});
                }
            }
        }
        return -1; // should never happen per problem guarantee
    }
};
