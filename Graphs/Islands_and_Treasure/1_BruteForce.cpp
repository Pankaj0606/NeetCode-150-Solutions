#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numIslandsWithTreasure(vector<string>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        int m = grid.size(), n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        int islands = 0;
        const vector<pair<int,int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        function<void(int,int,bool&)> dfs = [&](int r, int c, bool& hasTreasure){
            visited[r][c] = true;
            if (grid[r][c] == 'T') hasTreasure = true;
            for (auto [dr,dc] : dirs) {
                int nr = r + dr, nc = c + dc;
                if (nr<0||nr>=m||nc<0||nc>=n) continue;
                if (!visited[nr][nc] && (grid[nr][nc]=='L' || grid[nr][nc]=='T')) {
                    dfs(nr,nc,hasTreasure);
                }
            }
        };
        for (int i=0;i<m;++i){
            for (int j=0;j<n;++j){
                if (!visited[i][j] && (grid[i][j]=='L' || grid[i][j]=='T')) {
                    bool hasTreasure = false;
                    dfs(i,j,hasTreasure);
                    if (hasTreasure) ++islands;
                }
            }
        }
        return islands;
    }
};
