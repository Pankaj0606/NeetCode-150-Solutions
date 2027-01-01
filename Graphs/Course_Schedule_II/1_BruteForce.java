import java.util.*;
class Solution {
    public int[] findOrder(int numCourses, int[][] prerequisites) {
        List<Integer>[] adj = new List[numCourses];
        for (int i = 0; i < numCourses; i++) adj[i] = new ArrayList<>();
        for (int[] p : prerequisites) adj[p[1]].add(p[0]);
        boolean[] used = new boolean[numCourses];
        List<Integer> perm = new ArrayList<>();
        int[] result = new int[numCourses];
        if (backtrack(numCourses, adj, used, perm, result)) return result;
        return new int[0];
    }
    private boolean backtrack(int n, List<Integer>[] adj, boolean[] used,
                              List<Integer> perm, int[] result) {
        if (perm.size() == n) {
            if (isValid(perm, adj)) {
                for (int i = 0; i < n; i++) result[i] = perm.get(i);
                return true;
            }
            return false;
        }
        for (int i = 0; i < n; i++) {
            if (!used[i]) {
                used[i] = true;
                perm.add(i);
                if (backtrack(n, adj, used, perm, result)) return true;
                perm.remove(perm.size() - 1);
                used[i] = false;
            }
        }
        return false;
    }
    private boolean isValid(List<Integer> order, List<Integer>[] adj) {
        Set<Integer> done = new HashSet<>();
        for (int c : order) {
            for (int pre : adj[c]) {
                if (!done.contains(pre)) return false;
            }
            done.add(c);
        }
        return true;
    }
}
