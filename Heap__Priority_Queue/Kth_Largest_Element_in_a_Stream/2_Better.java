import java.util.*;

public class KthLargest {
    private int k;
    private TreeMap<Integer, Integer> map; // value -> count (acts like multiset)
    private int size; // total number of elements
    private int kthLargest; // cached k-th largest value
    private boolean validCache;

    public KthLargest(int k, int[] nums) {
        this.k = k;
        map = new TreeMap<>();
        size = 0;
        for (int num : nums) addInternal(num);
        updateCache();
    }

    private void addInternal(int val) {
        map.put(val, map.getOrDefault(val, 0) + 1);
        size++;
    }

    private void updateCache() {
        if (size < k) {
            validCache = false;
            return;
        }
        int cnt = 0;
        // iterate from highest to lowest
        for (Map.Entry<Integer, Integer> e : map.descendingMap().entrySet()) {
            cnt += e.getValue();
            if (cnt >= k) {
                kthLargest = e.getKey();
                validCache = true;
                return;
            }
        }
    }

    public int add(int val) {
        addInternal(val);
        // only recompute when size just reached k or when val could affect top k
        if (size == k) {
            updateCache();
        } else if (validCache && val > kthLargest) {
            // val entered top k, need to recompute
            updateCache();
        }
        return kthLargest;
    }
}
