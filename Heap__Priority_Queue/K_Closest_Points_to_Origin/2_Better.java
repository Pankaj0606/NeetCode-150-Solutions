import java.util.*;

class Solution {
    public int[][] kClosest(int[][] points, int k) {
        int n = points.length;
        if (k >= n) return points;
        // Max‑heap of size k (farthest on top)
        PriorityQueue<int[]> maxHeap = new PriorityQueue<>(k, (a, b) -> {
            long da = 1L * a[0] * a[0] + 1L * a[1] * a[1];
            long db = 1L * b[0] * b[0] + 1L * b[1] * b[1];
            return Long.compare(db, da); // reverse order
        });
        for (int[] p : points) {
            maxHeap.offer(p);
            if (maxHeap.size() > k) maxHeap.poll();
        }
        int[][] ans = new int[k][2];
        int i = 0;
        for (int[] p : maxHeap) {
            ans[i++] = p;
        }
        return ans; // order irrelevant
    }
}
