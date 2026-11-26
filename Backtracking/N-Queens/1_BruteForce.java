import java.util.*;
class Solution {
    public List<List<String>> solveNQueens(int n) {
        List<List<String>> res = new ArrayList<>();
        int[] board = new int[n];
        backtrack(0, n, board, res);
        return res;
    }
    private void backtrack(int row, int n, int[] board, List<List<String>> res) {
        if (row == n) {
            if (isValid(board, n)) {
                List<String> sol = new ArrayList<>();
                for (int i = 0; i < n; i++) {
                    char[] rowArr = new char[n];
                    Arrays.fill(rowArr, '.');
                    rowArr[board[i]] = 'Q';
                    sol.add(new String(rowArr));
                }
                res.add(sol);
            }
            return;
        }
        for (int col = 0; col < n; col++) {
            board[row] = col;
            backtrack(row + 1, n, board, res);
        }
    }
    private boolean isValid(int[] board, int n) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (board[i] == board[j] || Math.abs(board[i] - board[j]) == j - i) {
                    return false;
                }
            }
        }
        return true;
    }
}
