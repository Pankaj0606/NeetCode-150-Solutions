import java.util.*;
class Solution {
    public int jump(int[] nums) {
        int n = nums.length;
        if (n <= 1) return 0;
        boolean[] visited = new boolean[n];
        Queue<int[]> q = new ArrayDeque<>(); // {index, jumps}
        q.offer(new int[]{0, 0});
        visited[0] = true;
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int idx = cur[0];
            int steps = cur[1];
            int furthest = idx + nums[idx];
            if (furthest >= n - 1) return steps + 1;
            for (int nxt = idx + 1; nxt <= furthest && nxt < n; nxt++) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    q.offer(new int[]{nxt, steps + 1});
                }
            }
        }
        return -1; // unreachable (won't happen per constraints)
    }
}
