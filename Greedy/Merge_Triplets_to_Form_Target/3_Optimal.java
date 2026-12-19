import java.util.*;

class Solution {
    public boolean mergeTriplets(int[][] triplets, int[] target) {
        boolean hasX = false, hasY = false, hasZ = false;
        for (int[] t : triplets) {
            if (t[0] <= target[0] && t[1] <= target[1] && t[2] <= target[2]) {
                if (t[0] == target[0]) hasX = true;
                if (t[1] == target[1]) hasY = true;
                if (t[2] == target[2]) hasZ = true;
                if (hasX && hasY && hasZ) return true; // early exit
            }
        }
        return hasX && hasY && hasZ;
    }
}
