import java.util.*;
class Solution {
    public boolean validTree(int n, int[][] edges) {
        if (n == 0) return false;
        if (edges.length != n - 1) return false;
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; ++i) adj.add(new ArrayList<>());
        for (int[] e : edges) {
            int u = e[0], v = e[1];
            adj.get(u).add(v);
            adj.get(v).add(u);
        }
        boolean[] visited = new boolean[n];
        if (!dfs(0, -1, adj, visited)) return false;
        for (boolean v : visited) if (!v) return false;
        return true;
    }
    private boolean dfs(int node, int parent, List<List<Integer>> adj, boolean[] visited) {
        visited[node] = true;
        for (int nei : adj.get(node)) {
            if (!visited[nei]) {
                if (!dfs(nei, node, adj, visited)) return false;
            } else if (nei != parent) {
                return false; // cycle
            }
        }
        return true;
    }
}
