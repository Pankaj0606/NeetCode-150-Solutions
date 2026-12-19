#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool mergeTriplets(vector<vector<int>>& triplets, vector<int>& target) {
        bool hasX = false, hasY = false, hasZ = false;
        for (const auto& t : triplets) {
            if (t[0] <= target[0] && t[1] <= target[1] && t[2] <= target[2]) {
                if (t[0] == target[0]) hasX = true;
                if (t[1] == target[1]) hasY = true;
                if (t[2] == target[2]) hasZ = true;
                if (hasX && hasY && hasZ) return true; // early exit
            }
        }
        return hasX && hasY && hasZ;
    }
};
