import java.util.*;
class Solution {
    public int[] minInterval(int[][] intervals, int[] queries) {
        // The heap‑based sweep line is already optimal (O((N+Q) log N)).
        int n = intervals.length, m = queries.length;
        int[][] qs = new int[m][2];
        for (int i = 0; i < m; i++) qs[i] = new int[]{queries[i], i};
        Arrays.sort(qs, Comparator.comparingInt(a -> a[0]));
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));
        int[] ans = new int[m];
        Arrays.fill(ans, -1);
        PriorityQueue<int[]> pq = new PriorityQueue<>(Comparator.comparingInt(a -> a[0])); // {len, end}
        int i = 0;
        for (int[] qp : qs) {
            int q = qp[0], idx = qp[1];
            while (i < n && intervals[i][0] <= q) {
                int len = intervals[i][1] - intervals[i][0] + 1;
                pq.offer(new int[]{len, intervals[i][1]});
                i++;
            }
            while (!pq.isEmpty() && pq.peek()[1] < q) pq.poll();
            if (!pq.isEmpty()) ans[idx] = pq.peek()[0];
        }
        return ans;
    }
}
