import java.util.*;

public class Solution {
    private boolean dfs(int node, List<List<Integer>> adj, int[] state) {
        // state: 0 = unvisited, 1 = visiting, 2 = visited
        if (state[node] == 1) return false; // cycle
        if (state[node] == 2) return true;  // already processed in this start
        state[node] = 1;
        for (int nei : adj.get(node)) {
            if (!dfs(nei, adj, state)) return false;
        }
        state[node] = 2;
        return true;
    }

    public boolean canFinish(int numCourses, int[][] prerequisites) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < numCourses; ++i) adj.add(new ArrayList<>());
        for (int[] p : prerequisites) adj.get(p[1]).add(p[0]);
        // Brute‑force: fresh state for each start node
        for (int i = 0; i < numCourses; ++i) {
            int[] state = new int[numCourses];
            if (!dfs(i, adj, state)) return false;
        }
        return true;
    }
}
