import java.util.*;

class Solution {
    public int lastStoneWeight(int[] stones) {
        List<Integer> list = new ArrayList<>();
        for (int s : stones) list.add(s);
        while (list.size() > 1) {
            Collections.sort(list, Collections.reverseOrder());
            int a = list.remove(0);
            int b = list.remove(0);
            if (a != b) list.add(a - b);
        }
        return list.isEmpty() ? 0 : list.get(0);
    }
}
