#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> parent, rank;
    vector<bool> hasTreasure;
    DSU(int n): parent(n), rank(n,0), hasTreasure(n,false) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x){
        if (parent[x]==x) return x;
        return parent[x]=find(parent[x]);
    }
    void unite(int a, int b){
        a=find(a); b=find(b);
        if (a==b) return;
        if (rank[a]<rank[b]) swap(a,b);
        parent[b]=a;
        hasTreasure[a]=hasTreasure[a]||hasTreasure[b];
        if (rank[a]==rank[b]) ++rank[a];
    }
};

class Solution {
public:
    int numIslandsWithTreasure(vector<string>& grid){
        if (grid.empty()||grid[0].empty()) return 0;
        int m=grid.size(), n=grid[0].size();
        DSU dsu(m*n);
        auto idx=[&](int r,int c){return r*n+c;};
        const vector<pair<int,int>> dirs={{1,0},{0,1}}; // only right & down to avoid double work
        for(int i=0;i<m;++i){
            for(int j=0;j<n;++j){
                if(grid[i][j]=='L' || grid[i][j]=='T'){
                    if(grid[i][j]=='T') dsu.hasTreasure[idx(i,j)]=true;
                    for(auto [dr,dc]:dirs){
                        int ni=i+dr, nj=j+dc;
                        if(ni<m && nj<n && (grid[ni][nj]=='L' || grid[ni][nj]=='T')){
                            dsu.unite(idx(i,j), idx(ni,nj));
                        }
                    }
                }
            }
        }
        unordered_set<int> seen;
        int ans=0;
        for(int i=0;i<m;++i){
            for(int j=0;j<n;++j){
                if(grid[i][j]=='L' || grid[i][j]=='T'){
                    int root=dsu.find(idx(i,j));
                    if(seen.insert(root).second && dsu.hasTreasure[root]) ++ans;
                }
            }
        }
        return ans;
    }
};
