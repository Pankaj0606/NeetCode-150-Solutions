#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        while (stones.size() > 1) {
            sort(stones.begin(), stones.end(), greater<int>());
            int a = stones[0];
            int b = stones[1];
            stones.erase(stones.begin()); // remove a
            stones.erase(stones.begin()); // remove b (now at index 0)
            if (a != b) stones.push_back(a - b);
        }
        return stones.empty() ? 0 : stones[0];
    }
};
