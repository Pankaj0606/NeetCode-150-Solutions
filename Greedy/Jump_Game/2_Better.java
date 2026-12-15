class Solution {
    private enum Index { GOOD, BAD, UNKNOWN }
    public boolean canJump(int[] nums) {
        Index[] memo = new Index[nums.length];
        java.util.Arrays.fill(memo, Index.UNKNOWN);
        memo[nums.length - 1] = Index.GOOD;
        return canJumpFrom(0, nums, memo);
    }
    private boolean canJumpFrom(int pos, int[] nums, Index[] memo) {
        if (memo[pos] != Index.UNKNOWN) {
            return memo[pos] == Index.GOOD;
        }
        int furthest = Math.min(nums.length - 1, pos + nums[pos]);
        for (int next = pos + 1; next <= furthest; next++) {
            if (canJumpFrom(next, nums, memo)) {
                memo[pos] = Index.GOOD;
                return true;
            }
        }
        memo[pos] = Index.BAD;
        return false;
    }
}
