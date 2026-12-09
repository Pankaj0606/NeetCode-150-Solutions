import java.util.*;
class Solution {
    public int eraseOverlapIntervals(int[][] intervals) {
        int n = intervals.length;
        if (n == 0) return 0;
        int best = 0;
        // Enumerate all subsets via bitmask (works only for small n)
        for (int mask = 0; mask < (1 << n); mask++) {
            List<int[]> chosen = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) != 0) {
                    chosen.add(intervals[i]);
                }
            }
            chosen.sort(Comparator.comparingInt(a -> a[0]));
            boolean ok = true;
            for (int i = 1; i < chosen.size() && ok; i++) {
                if (chosen.get(i)[0] < chosen.get(i-1)[1]) ok = false;
            }
            if (ok) best = Math.max(best, chosen.size());
        }
        return n - best;
    }
}
