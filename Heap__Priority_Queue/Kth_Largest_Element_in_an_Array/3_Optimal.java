import java.util.*;
class Solution {
    public int kthLargestElement(int[] nums, int k) {
        int target = nums.length - k;
        return quickSelect(nums, 0, nums.length - 1, target);
    }
    private int quickSelect(int[] a, int left, int right, int idx) {
        if (left == right) return a[left];
        int pivot = a[left + (int)(Math.random() * (right - left + 1))];
        int l = left, r = right;
        while (l <= r) {
            while (a[l] < pivot) l++;
            while (a[r] > pivot) r--;
            if (l <= r) {
                int tmp = a[l];
                a[l] = a[r];
                a[r] = tmp;
                l++;
                r--;
            }
        }
        if (idx <= r) return quickSelect(a, left, r, idx);
        if (idx >= l) return quickSelect(a, l, right, idx);
        return a[idx];
    }
}
