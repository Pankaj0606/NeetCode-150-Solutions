import java.util.*;
class Solution {
    public int[] findOrder(int numCourses, int[][] prerequisites) {
        List<Integer>[] adj = new List[numCourses];
        for (int i = 0; i < numCourses; i++) adj[i] = new ArrayList<>();
        for (int[] p : prerequisites) adj[p[1]].add(p[0]);
        int[] state = new int[numCourses]; // 0=unvisited,1=visiting,2=visited
        List<Integer> order = new ArrayList<>();
        for (int i = 0; i < numCourses; i++) {
            if (state[i] == 0 && !dfs(i, adj, state, order)) return new int[0];
        }
        Collections.reverse(order);
        int[] res = new int[numCourses];
        for (int i = 0; i < numCourses; i++) res[i] = order.get(i);
        return res;
    }
    private boolean dfs(int u, List<Integer>[] adj, int[] state, List<Integer> order) {
        if (state[u] == 1) return false; // cycle
        if (state[u] == 2) return true;  // already processed
        state[u] = 1;
        for (int v : adj[u]) {
            if (!dfs(v, adj, state, order)) return false;
        }
        state[u] = 2;
        order.add(u);
        return true;
    }
}
