#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);
        vector<int> order;
        vector<int> perm;
        vector<bool> used(numCourses, false);
        function<bool()> valid = [&]() {
            unordered_set<int> done;
            for (int c : perm) {
                for (int pre : adj[c]) {
                    if (done.find(pre) == done.end()) return false;
                }
                done.insert(c);
            }
            return true;
        };
        bool found = false;
        function<void()> backtrack = [&]() {
            if (found) return;
            if ((int)perm.size() == numCourses) {
                if (valid()) {
                    order = perm;
                    found = true;
                }
                return;
            }
            for (int i = 0; i < numCourses; ++i) {
                if (!used[i]) {
                    used[i] = true;
                    perm.push_back(i);
                    backtrack();
                    perm.pop_back();
                    used[i] = false;
                }
            }
        };
        backtrack();
        return order;
    }
};
