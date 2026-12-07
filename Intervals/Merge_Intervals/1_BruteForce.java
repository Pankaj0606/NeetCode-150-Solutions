class Solution {
    public int[][] merge(int[][] intervals) {
        if (intervals.length == 0) return new int[0][];
        java.util.List<int[]> list = new java.util.ArrayList<>();
        for (int[] iv : intervals) list.add(iv);
        boolean changed = true;
        while (changed) {
            changed = false;
            outer:
            for (int i = 0; i < list.size(); i++) {
                for (int j = i + 1; j < list.size(); j++) {
                    int[] a = list.get(i);
                    int[] b = list.get(j);
                    if (Math.max(a[0], b[0]) <= Math.min(a[1], b[1])) {
                        int[] merged = new int[]{Math.min(a[0], b[0]), Math.max(a[1], b[1])};
                        list.set(i, merged);
                        list.remove(j);
                        changed = true;
                        break outer;
                    }
                }
            }
        }
        return list.toArray(new int[list.size()][]);
    }
}
