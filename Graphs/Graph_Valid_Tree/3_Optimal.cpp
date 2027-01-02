#include <bits/stdc++.h>
using namespace std;
class DSU {
public:
    vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n,0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x]==x? x : parent[x]=find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false; // already connected -> cycle
        if (rank[a] < rank[b]) swap(a,b);
        parent[b] = a;
        if (rank[a] == rank[b]) ++rank[a];
        return true;
    }
};
class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if (n == 0) return false;
        if ((int)edges.size() != n - 1) return false; // necessary condition
        DSU dsu(n);
        for (auto &e : edges) {
            int u = e[0], v = e[1];
            if (!dsu.unite(u, v)) return false; // cycle detected
        }
        // If we reach here, no cycles and edge count is n-1 => connected
        return true;
    }
};
