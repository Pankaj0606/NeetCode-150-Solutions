import java.util.*;

public class Solution {
    private boolean dfs(int node, List<List<Integer>> adj, int[] visited, int[] onPath) {
        if (onPath[node] == 1) return false; // cycle
        if (visited[node] == 1) return true; // already safe
        onPath[node] = 1;
        for (int nei : adj.get(node)) {
            if (!dfs(nei, adj, visited, onPath)) return false;
        }
        onPath[node] = 0;
        visited[node] = 1; // mark safe
        return true;
    }

    public boolean canFinish(int numCourses, int[][] prerequisites) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < numCourses; ++i) adj.add(new ArrayList<>());
        for (int[] p : prerequisites) adj.get(p[1]).add(p[0]);
        int[] visited = new int[numCourses];
        int[] onPath = new int[numCourses];
        for (int i = 0; i < numCourses; ++i) {
            if (!dfs(i, adj, visited, onPath)) return false;
        }
        return true;
    }
}
