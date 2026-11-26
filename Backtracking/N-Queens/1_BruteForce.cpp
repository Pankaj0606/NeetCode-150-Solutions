#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<int> board(n);
        vector<vector<string>> res;
        function<bool(const vector<int>&)> valid = [&](const vector<int>& b){
            for(int i=0;i<n;i++){
                for(int j=i+1;j<n;j++){
                    if(b[i]==b[j]||abs(b[i]-b[j])==j-i) return false;
                }
            }
            return true;
        };
        function<void(int)> dfs = [&](int row){
            if(row==n){
                if(valid(board)){
                    vector<string> sol(n,string(n,'.'));
                    for(int i=0;i<n;i++) sol[i][board[i]]='Q';
                    res.push_back(sol);
                }
                return;
            }
            for(int col=0;col<n;col++){
                board[row]=col;
                dfs(row+1);
            }
        };
        dfs(0);
        return res;
    }
};
