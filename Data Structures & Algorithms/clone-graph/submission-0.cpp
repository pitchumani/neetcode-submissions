/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    unordered_map<int, Node*> allNodes;
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        // clone by BFS
        unordered_map<Node*, Node*> clonedNodesMap;
        queue<Node*> pendingQ;
        auto clonedRoot = new Node(node->val);
        clonedNodesMap[node] = clonedRoot;
        pendingQ.push(node);
        while (!pendingQ.empty()) {
            auto curr = pendingQ.front();
            pendingQ.pop();
            for (auto &n: curr->neighbors) {
                Node *clone;
                if (clonedNodesMap.find(n) == clonedNodesMap.end()) {
                    clone = new Node(n->val);
                    clonedNodesMap[n] = clone;
                    pendingQ.push(n);
                } else {
                    clone = clonedNodesMap[n];
                }
                clonedNodesMap[curr]->neighbors.push_back(clone);
            }
        }
        return clonedRoot;
    }
};
