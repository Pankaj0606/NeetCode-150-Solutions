import java.util.*;

class DSU {
    int[] parent, rank;
    DSU(int n) {
        parent = new int[n];
        rank = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void union(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) {
            parent[ra] = rb;
        } else if (rank[ra] > rank[rb]) {
            parent[rb] = ra;
        } else {
            parent[rb] = ra;
            rank[ra]++;
        }
    }
}

class Solution {
    public void solve(char[][] board) {
        int n = board.length;
        if (n == 0) return;
        int m = board[0].length;
        int total = n * m;
        int virtualNode = total; // extra node for border
        DSU dsu = new DSU(total + 1);
        int[][] dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        
        // Helper to convert (i,j) to index
        java.util.function.BiFunction<Integer,Integer,Integer> idx = (i,j) -> i * m + j;
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (board[i][j] != 'O') continue;
                if (i == 0 || i == n-1 || j == 0 || j == m-1) {
                    dsu.union(idx.apply(i,j), virtualNode);
                }
                for (int[] d : dirs) {
                    int ni = i + d[0];
                    int nj = j + d[1];
                    if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
                    if (board[ni][nj] == 'O') {
                        dsu.union(idx.apply(i,j), idx.apply(ni,nj));
                    }
                }
            }
        }
        // Flip cells not connected to virtual node
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (board[i][j] == 'O' && dsu.find(idx.apply(i,j)) != dsu.find(virtualNode)) {
                    board[i][j] = 'X';
                }
            }
        }
    }
}
