#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int n = board.size();
        if (n == 0) return;
        int m = board[0].size();
        vector<vector<int>> visited(n, vector<int>(m, 0));
        vector<pair<int,int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        
        auto bfs = [&](int si, int sj) {
            queue<pair<int,int>> q;
            vector<pair<int,int>> region;
            bool touchesBorder = false;
            q.push({si,sj});
            visited[si][sj] = 1;
            region.push_back({si,sj});
            if (si==0 || si==n-1 || sj==0 || sj==m-1) touchesBorder = true;
            while(!q.empty()) {
                auto [i,j] = q.front(); q.pop();
                for (auto [di,dj]: dirs) {
                    int ni=i+di, nj=j+dj;
                    if (ni<0||ni>=n||nj<0||nj>=m) continue;
                    if (!visited[ni][nj] && board[ni][nj]=='O') {
                        visited[ni][nj]=1;
                        q.push({ni,nj});
                        region.push_back({ni,nj});
                        if (ni==0||ni==n-1||nj==0||nj==m-1) touchesBorder = true;
                    }
                }
            }
            if (!touchesBorder) {
                for (auto &p: region) board[p.first][p.second] = 'X';
            }
        };
        
        for (int i=0;i<n;++i) {
            for (int j=0;j<m;++j) {
                if (!visited[i][j] && board[i][j]=='O') {
                    bfs(i,j);
                }
            }
        }
    }
};
