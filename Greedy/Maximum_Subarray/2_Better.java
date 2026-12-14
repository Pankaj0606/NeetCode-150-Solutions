class Solution {
    public int maxSubArray(int[] nums) {
        return helper(nums, 0, nums.length - 1);
    }
    private int helper(int[] nums, int l, int r) {
        if (l == r) return nums[l];
        int m = l + (r - l) / 2;
        int leftAns = helper(nums, l, m);
        int rightAns = helper(nums, m + 1, r);
        int leftCross = Integer.MIN_VALUE, sum = 0;
        for (int i = m; i >= l; i--) {
            sum += nums[i];
            leftCross = Math.max(leftCross, sum);
        }
        int rightCross = Integer.MIN_VALUE;
        sum = 0;
        for (int i = m + 1; i <= r; i++) {
            sum += nums[i];
            rightCross = Math.max(rightCross, sum);
        }
        int crossAns = leftCross + rightCross;
        return Math.max(Math.max(leftAns, rightAns), crossAns);
    }
}
