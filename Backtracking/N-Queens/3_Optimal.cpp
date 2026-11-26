#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> res;
        vector<string> board(n,string(n,'.'));
        function<void(int,int,int,int)> dfs = [&](int row,int cols,int d1,int d2){
            if(row==n){
                res.push_back(board);
                return;
            }
            int available = ((1<<n)-1) & ~(cols|d1|d2);
            while(available){
                int bit = available & -available; // lowest set bit
                int col = __builtin_ctz(bit);
                board[row][col]='Q';
                dfs(row+1, cols|bit, (d1|bit)<<1, (d2|bit)>>1);
                board[row][col]='.';
                available &= available-1; // clear lowest set bit
            }
        };
        dfs(0,0,0,0);
        return res;
    }
};
