#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        // frequency map
        unordered_map<char,int> freq;
        for(char t: tasks) freq[t]++;
        // vector of (count, task)
        vector<pair<int,char>> vec;
        for(auto &p: freq) vec.push_back({p.second, p.first});
        int time = 0;
        while(!vec.empty()) {
            // sort descending by remaining count each round (brute force)
            sort(vec.begin(), vec.end(), [](const auto &a, const auto &b){return a.first > b.first;});
            int i = 0;
            vector<pair<int,char>> next;
            // try to schedule up to n+1 tasks in this round
            for(int slot = 0; slot <= n; ++slot) {
                if(i < (int)vec.size()) {
                    // execute task i
                    if(--vec[i].first > 0) next.push_back(vec[i]);
                    ++i;
                }
                ++time; // each slot (task or idle) consumes time
                if(i >= (int)vec.size()) {
                    // no more distinct tasks left for this round
                    if(next.empty()) break; // all work done, exit early
                }
            }
            vec = move(next);
        }
        return time;
    }
};
