#include <vector>
using namespace std;

enum Index { GOOD, BAD, UNKNOWN };

class Solution {
public:
    bool canJumpFromPosition(int position, const vector<int>& nums, vector<Index>& memo) {
        if (memo[position] != UNKNOWN) return memo[position] == GOOD;
        int furthestJump = min((int)nums.size() - 1, position + nums[position]);
        for (int nextPos = position + 1; nextPos <= furthestJump; ++nextPos) {
            if (canJumpFromPosition(nextPos, nums, memo)) {
                memo[position] = GOOD;
                return true;
            }
        }
        memo[position] = BAD;
        return false;
    }
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        vector<Index> memo(n, UNKNOWN);
        memo[n - 1] = GOOD;
        return canJumpFromPosition(0, nums, memo);
    }
};
