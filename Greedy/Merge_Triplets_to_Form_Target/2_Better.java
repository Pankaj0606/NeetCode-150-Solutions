import java.util.*;

class Solution {
    public boolean mergeTriplets(int[][] triplets, int[] target) {
        int max0 = 0, max1 = 0, max2 = 0;
        for (int[] t : triplets) {
            if (t[0] <= target[0] && t[1] <= target[1] && t[2] <= target[2]) {
                max0 = Math.max(max0, t[0]);
                max1 = Math.max(max1, t[1]);
                max2 = Math.max(max2, t[2]);
            }
        }
        return max0 == target[0] && max1 == target[1] && max2 == target[2];
    }
}
