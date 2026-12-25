import java.util.*;

public class Solution {
    private static class DSU {
        int[] parent, rank;
        boolean[] hasTreasure;
        DSU(int n) {
            parent = new int[n];
            rank = new int[n];
            hasTreasure = new boolean[n];
            for (int i = 0; i < n; i++) parent[i] = i;
        }
        int find(int x) {
            if (parent[x] != x) parent[x] = find(parent[x]);
            return parent[x];
        }
        void union(int a, int b) {
            int ra = find(a), rb = find(b);
            if (ra == rb) return;
            if (rank[ra] < rank[rb]) { int tmp = ra; ra = rb; rb = tmp; }
            parent[rb] = ra;
            hasTreasure[ra] = hasTreasure[ra] || hasTreasure[rb];
            if (rank[ra] == rank[rb]) rank[ra]++;
        }
    }

    public int numIslandsWithTreasure(char[][] grid) {
        if (grid == null || grid.length == 0) return 0;
        int m = grid.length, n = grid[0].length;
        DSU dsu = new DSU(m * n);
        int[][] dirs = {{1,0},{0,1}}; // right & down
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'L' || grid[i][j] == 'T') {
                    int idx = i * n + j;
                    if (grid[i][j] == 'T') dsu.hasTreasure[idx] = true;
                    for (int[] d : dirs) {
                        int ni = i + d[0], nj = j + d[1];
                        if (ni < m && nj < n && (grid[ni][nj] == 'L' || grid[ni][nj] == 'T')) {
                            dsu.union(idx, ni * n + nj);
                        }
                    }
                }
            }
        }
        Set<Integer> seen = new HashSet<>();
        int ans = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'L' || grid[i][j] == 'T') {
                    int root = dsu.find(i * n + j);
                    if (!seen.contains(root)) {
                        seen.add(root);
                        if (dsu.hasTreasure[root]) ans++;
                    }
                }
            }
        }
        return ans;
    }
}
