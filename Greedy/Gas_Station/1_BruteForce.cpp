#include <vector>
using namespace std;
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n = gas.size();
        for (int start = 0; start < n; ++start) {
            int tank = 0;
            bool ok = true;
            for (int i = 0; i < n; ++i) {
                int idx = (start + i) % n;
                tank += gas[idx] - cost[idx];
                if (tank < 0) { ok = false; break; }
            }
            if (ok) return start;
        }
        return -1;
    }
};
