class Solution {
    public int[] minInterval(int[][] intervals, int[] queries) {
        int m = queries.length;
        int[] ans = new int[m];
        for (int i = 0; i < m; i++) {
            int q = queries[i];
            int best = Integer.MAX_VALUE;
            for (int[] iv : intervals) {
                if (iv[0] <= q && q <= iv[1]) {
                    best = Math.min(best, iv[1] - iv[0] + 1);
                }
            }
            ans[i] = best == Integer.MAX_VALUE ? -1 : best;
        }
        return ans;
    }
}
