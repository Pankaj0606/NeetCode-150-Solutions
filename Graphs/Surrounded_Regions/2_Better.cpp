#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int n = board.size();
        if (n == 0) return;
        int m = board[0].size();
        vector<pair<int,int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        
        auto bfs = [&](int si, int sj) {
            queue<pair<int,int>> q;
            q.push({si,sj});
            board[si][sj] = 'E'; // temporary mark for safe
            while(!q.empty()) {
                auto [i,j] = q.front(); q.pop();
                for (auto [di,dj]: dirs) {
                    int ni=i+di, nj=j+dj;
                    if (ni<0||ni>=n||nj<0||nj>=m) continue;
                    if (board[ni][nj]=='O') {
                        board[ni][nj] = 'E';
                        q.push({ni,nj});
                    }
                }
            }
        };
        // Start from border cells
        for (int i=0;i<n;++i) {
            if (board[i][0]=='O') bfs(i,0);
            if (board[i][m-1]=='O') bfs(i,m-1);
        }
        for (int j=0;j<m;++j) {
            if (board[0][j]=='O') bfs(0,j);
            if (board[n-1][j]=='O') bfs(n-1,j);
        }
        // Flip and restore
        for (int i=0;i<n;++i) {
            for (int j=0;j<m;++j) {
                if (board[i][j]=='O') board[i][j] = 'X';
                else if (board[i][j]=='E') board[i][j] = 'O';
            }
        }
    }
};
