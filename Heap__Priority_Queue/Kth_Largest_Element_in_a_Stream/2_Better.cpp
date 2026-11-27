#include <bits/stdc++.h>
using namespace std;

class KthLargest {
    int k;
    multiset<int> ms; // sorted ascending
    // iterator pointing to the k-th largest (i.e., (size - k)th element)
    multiset<int>::iterator kthIt;
public:
    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int x : nums) ms.insert(x);
        // ensure iterator is valid even if size < k
        if (ms.size() >= (size_t)k) {
            kthIt = next(ms.begin(), ms.size() - k);
        } else {
            kthIt = ms.end(); // placeholder, will be updated after enough inserts
        }
    }
    int add(int val) {
        size_t oldSize = ms.size();
        ms.insert(val);
        // Update iterator only if we have at least k elements now
        if (ms.size() >= (size_t)k) {
            if (oldSize < (size_t)k) {
                // we just reached size k, set iterator to smallest element
                kthIt = ms.begin();
            } else {
                // size was already >= k, adjust iterator based on where val was inserted
                if (val >= *kthIt) {
                    // new element is in the top k, move iterator one step left
                    --kthIt;
                }
                // else, iterator stays the same
            }
            return *kthIt;
        }
        // Not enough elements yet
        return *ms.rbegin(); // return max (or any defined behavior)
    }
};
