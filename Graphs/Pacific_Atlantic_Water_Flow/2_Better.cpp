#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty() || heights[0].empty()) return {};
        m = heights.size(); n = heights[0].size();
        memoPac.assign(m, vector<int>(n, 0));
        memoAtl.assign(m, vector<int>(n, 0));
        vector<vector<int>> ans;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (canReach(heights, i, j, true) && canReach(heights, i, j, false))
                    ans.push_back({i, j});
            }
        }
        return ans;
    }
private:
    int m, n;
    vector<vector<int>> memoPac, memoAtl;
    const vector<int> dirs = {0, 1, 0, -1, 0};
    bool canReach(const vector<vector<int>>& h, int x, int y, bool pacific) {
        vector<vector<int>>& memo = pacific ? memoPac : memoAtl;
        if (memo[x][y] != 0) return memo[x][y] == 1;
        if (pacific && (x == 0 || y == 0)) return memo[x][y] = 1, true;
        if (!pacific && (x == m - 1 || y == n - 1)) return memo[x][y] = 1, true;
        for (int k = 0; k < 4; ++k) {
            int nx = x + dirs[k];
            int ny = y + dirs[k + 1];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (h[nx][ny] > h[x][y]) continue; // must flow downhill or equal
            if (canReach(h, nx, ny, pacific)) return memo[x][y] = 1, true;
        }
        memo[x][y] = -1;
        return false;
    }
};
