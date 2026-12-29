#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> parent, rankv;
    DSU(int n): parent(n), rankv(n,0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x]==x? x : parent[x]=find(parent[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a==b) return;
        if (rankv[a] < rankv[b]) swap(a,b);
        parent[b] = a;
        if (rankv[a]==rankv[b]) ++rankv[a];
    }
};

class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int n = board.size();
        if (n==0) return;
        int m = board[0].size();
        int total = n*m;
        int virtualNode = total; // extra node representing border
        DSU dsu(total+1);
        auto idx = [&](int i,int j){ return i*m + j; };
        vector<pair<int,int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        // Union border O's with virtual node and internal O's with neighbours
        for (int i=0;i<n;++i) {
            for (int j=0;j<m;++j) {
                if (board[i][j]!='O') continue;
                if (i==0||i==n-1||j==0||j==m-1) {
                    dsu.unite(idx(i,j), virtualNode);
                }
                for (auto [di,dj]: dirs) {
                    int ni=i+di, nj=j+dj;
                    if (ni<0||ni>=n||nj<0||nj>=m) continue;
                    if (board[ni][nj]=='O') {
                        dsu.unite(idx(i,j), idx(ni,nj));
                    }
                }
            }
        }
        // Flip cells not connected to virtual node
        for (int i=0;i<n;++i) {
            for (int j=0;j<m;++j) {
                if (board[i][j]=='O' && dsu.find(idx(i,j)) != dsu.find(virtualNode)) {
                    board[i][j] = 'X';
                }
            }
        }
    }
};
