import java.util.*;

class Solution {
    public boolean mergeTriplets(int[][] triplets, int[] target) {
        int n = triplets.length;
        int total = 1 << n; // all subsets
        for (int mask = 0; mask < total; mask++) {
            int[] cur = new int[]{0, 0, 0};
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) != 0) {
                    cur[0] = Math.max(cur[0], triplets[i][0]);
                    cur[1] = Math.max(cur[1], triplets[i][1]);
                    cur[2] = Math.max(cur[2], triplets[i][2]);
                }
            }
            if (Arrays.equals(cur, target)) return true;
        }
        return false;
    }
}
