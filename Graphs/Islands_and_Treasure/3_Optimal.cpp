#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numIslandsWithTreasure(vector<string>& grid){
        if(grid.empty()||grid[0].empty()) return 0;
        int m=grid.size(), n=grid[0].size();
        int islands=0;
        const vector<pair<int,int>> dirs={{1,0},{-1,0},{0,1},{0,-1}};
        for(int i=0;i<m;++i){
            for(int j=0;j<n;++j){
                if(grid[i][j]=='L' || grid[i][j]=='T'){
                    bool hasTreasure=false;
                    stack<pair<int,int>> st; st.push({i,j});
                    while(!st.empty()){
                        auto [r,c]=st.top(); st.pop();
                        if(r<0||r>=m||c<0||c>=n) continue;
                        char &cell=grid[r][c];
                        if(cell=='W') continue;
                        if(cell=='T') hasTreasure=true;
                        cell='W'; // mark visited
                        for(auto [dr,dc]:dirs) st.push({r+dr,c+dc});
                    }
                    if(hasTreasure) ++islands;
                }
            }
        }
        return islands;
    }
};
