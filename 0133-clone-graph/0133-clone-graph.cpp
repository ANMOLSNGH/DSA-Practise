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
    Node* cloneGraph(Node* node) {
        if(!node) return nullptr;

        Node* cNode = new Node(node->val);
        queue<Node*>q;
        q.push(node);
        unordered_map<Node*,Node*>mp;
        mp[node] = cNode;
        while(!q.empty()) {
            Node* curr = q.front();
            q.pop();
            if(mp.find(curr)==mp.end()) {
                mp[curr] = new Node(curr->val);
            }

            Node* clone = mp[curr];

            for(Node* ngbr : curr->neighbors) {
                if(mp.find(ngbr)!=mp.end()) {
                    clone->neighbors.push_back(mp[ngbr]);
                    continue;
                }
                Node* cNgbr = new Node(ngbr->val);
                mp[ngbr] = cNgbr;
                clone->neighbors.push_back(cNgbr);
                q.push(ngbr);
            }
        }
        return cNode;
    }
};