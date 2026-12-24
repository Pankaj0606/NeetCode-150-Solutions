class Solution {
    public Node cloneGraph(Node node) {
        if (node == null) return null;
        Map<Node, Node> map = new HashMap<>();
        Queue<Node> q = new LinkedList<>();
        q.offer(node);
        map.put(node, new Node(node.val));
        // First pass – clone nodes
        while (!q.isEmpty()) {
            Node cur = q.poll();
            for (Node nei : cur.neighbors) {
                if (!map.containsKey(nei)) {
                    map.put(nei, new Node(nei.val));
                    q.offer(nei);
                }
            }
        }
        // Second pass – copy edges
        for (Node orig : map.keySet()) {
            Node copy = map.get(orig);
            for (Node nei : orig.neighbors) {
                copy.neighbors.add(map.get(nei));
            }
        }
        return map.get(node);
    }
}
