#include <vector>
using namespace std;

class Solution {
public:
    bool canJumpFromPosition(int position, const vector<int>& nums) {
        if (position >= (int)nums.size() - 1) return true;
        int furthestJump = min((int)nums.size() - 1, position + nums[position]);
        for (int nextPos = position + 1; nextPos <= furthestJump; ++nextPos) {
            if (canJumpFromPosition(nextPos, nums)) return true;
        }
        return false;
    }
    bool canJump(vector<int>& nums) {
        return canJumpFromPosition(0, nums);
    }
};
