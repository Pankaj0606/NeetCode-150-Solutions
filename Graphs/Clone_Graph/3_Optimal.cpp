class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> mp;
        // First pass – clone nodes
        queue<Node*> q;
        q.push(node);
        mp[node] = new Node(node->val);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            for (Node* nei : cur->neighbors) {
                if (!mp.count(nei)) {
                    mp[nei] = new Node(nei->val);
                    q.push(nei);
                }
            }
        }
        // Second pass – copy edges
        for (auto& p : mp) {
            Node* orig = p.first;
            Node* copy = p.second;
            for (Node* nei : orig->neighbors) {
                copy->neighbors.push_back(mp[nei]);
            }
        }
        return mp[node];
    }
};
