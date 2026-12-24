class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> mp;
        return dfs(node, mp);
    }
private:
    Node* dfs(Node* node, unordered_map<Node*, Node*>& mp) {
        if (mp.count(node)) return mp[node];
        Node* copy = new Node(node->val);
        mp[node] = copy;
        for (Node* nei : node->neighbors) {
            copy->neighbors.push_back(dfs(nei, mp));
        }
        return copy;
    }
};
