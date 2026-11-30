import java.util.*;
class Solution {
    public int kthLargestElement(int[] nums, int k) {
        Arrays.sort(nums);
        return nums[nums.length - k];
    }
}
