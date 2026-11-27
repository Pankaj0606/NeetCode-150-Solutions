import java.util.*;

public class KthLargest {
    private int k;
    private List<Integer> stream;

    public KthLargest(int k, int[] nums) {
        this.k = k;
        stream = new ArrayList<>();
        for (int num : nums) stream.add(num);
    }

    public int add(int val) {
        stream.add(val);
        // sort descending each time
        stream.sort(Collections.reverseOrder());
        return stream.get(k - 1);
    }
}
