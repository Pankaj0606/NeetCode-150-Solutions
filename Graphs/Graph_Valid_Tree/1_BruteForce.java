import java.util.*;
class Solution {
    public boolean validTree(int n, int[][] edges) {
        if (n == 0) return false;
        if (edges.length != n - 1) return false;
        // adjacency matrix
        int[][] adj = new int[n][n];
        for (int[] e : edges) {
            int u = e[0], v = e[1];
            adj[u][v] = adj[v][u] = 1;
        }
        boolean[] visited = new boolean[n];
        if (!dfs(0, -1, adj, visited)) return false;
        for (boolean v : visited) if (!v) return false;
        return true;
    }
    private boolean dfs(int node, int parent, int[][] adj, boolean[] visited) {
        visited[node] = true;
        for (int nei = 0; nei < adj.length; ++nei) {
            if (adj[node][nei] == 0) continue;
            if (!visited[nei]) {
                if (!dfs(nei, node, adj, visited)) return false;
            } else if (nei != parent) {
                return false; // cycle
            }
        }
        return true;
    }
}
