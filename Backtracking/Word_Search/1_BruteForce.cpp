#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (board[i][j] == word[0]) {
                    vector<vector<bool>> visited(m, vector<bool>(n, false));
                    if (dfs(board, word, 0, i, j, visited))
                        return true;
                }
            }
        }
        return false;
    }

private:
    bool dfs(const vector<vector<char>>& board, const string& word, int idx,
             int r, int c, vector<vector<bool>> visited) {
        if (idx == (int)word.size()) return true;
        int m = board.size();
        int n = board[0].size();
        if (r < 0 || r >= m || c < 0 || c >= n) return false;
        if (visited[r][c] || board[r][c] != word[idx]) return false;
        // copy visited for the next recursion (brute‑force style)
        visited[r][c] = true;
        // explore four directions
        static const int dr[4] = {-1, 1, 0, 0};
        static const int dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; ++d) {
            if (dfs(board, word, idx + 1, r + dr[d], c + dc[d], visited))
                return true;
        }
        return false;
    }
};
