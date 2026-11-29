import java.util.*;

class Solution {
    public int[][] kClosest(int[][] points, int k) {
        int n = points.length;
        if (k >= n) return points;
        // Pair distance with index
        long[] dists = new long[n];
        for (int i = 0; i < n; i++) {
            long x = points[i][0];
            long y = points[i][1];
            dists[i] = x * x + y * y;
        }
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        Arrays.sort(idx, Comparator.comparingLong(i -> dists[i]));
        int[][] ans = new int[k][2];
        for (int i = 0; i < k; i++) {
            ans[i] = points[idx[i]];
        }
        return ans;
    }
}
