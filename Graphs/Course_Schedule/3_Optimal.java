import java.util.*;

public class Solution {
    public boolean canFinish(int numCourses, int[][] prerequisites) {
        List<List<Integer>> adj = new ArrayList<>();
        int[] indeg = new int[numCourses];
        for (int i = 0; i < numCourses; ++i) adj.add(new ArrayList<>());
        for (int[] p : prerequisites) {
            adj.get(p[1]).add(p[0]);
            indeg[p[0]]++;
        }
        Queue<Integer> q = new ArrayDeque<>();
        for (int i = 0; i < numCourses; ++i) if (indeg[i] == 0) q.offer(i);
        int processed = 0;
        while (!q.isEmpty()) {
            int cur = q.poll();
            processed++;
            for (int nxt : adj.get(cur)) {
                if (--indeg[nxt] == 0) q.offer(nxt);
            }
        }
        return processed == numCourses;
    }
}
