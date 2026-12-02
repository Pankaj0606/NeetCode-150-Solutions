#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        unordered_map<char,int> freq;
        for(char t: tasks) freq[t]++;
        priority_queue<int> pq;
        for(auto &p: freq) pq.push(p.second);
        int time = 0;
        while(!pq.empty()) {
            vector<int> temp; // tasks executed this cycle with remaining count
            int slots = n + 1;
            for(int i = 0; i < slots; ++i) {
                if(!pq.empty()) {
                    int cnt = pq.top(); pq.pop();
                    if(--cnt > 0) temp.push_back(cnt);
                }
                ++time; // each slot consumes time (task or idle)
                if(pq.empty() && temp.empty()) {
                    // all tasks finished, no need to waste remaining slots
                    break;
                }
            }
            for(int cnt: temp) pq.push(cnt);
            // if heap still has tasks, the loop will add idle time implicitly in the next iteration
        }
        return time;
    }
};
