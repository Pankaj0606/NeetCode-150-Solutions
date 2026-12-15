class Solution {
    public boolean canJump(int[] nums) {
        return canJumpFrom(0, nums);
    }
    private boolean canJumpFrom(int position, int[] nums) {
        if (position >= nums.length - 1) return true;
        int furthest = Math.min(nums.length - 1, position + nums[position]);
        for (int next = position + 1; next <= furthest; next++) {
            if (canJumpFrom(next, nums)) return true;
        }
        return false;
    }
}
