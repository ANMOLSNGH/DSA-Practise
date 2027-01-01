/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    map<pair<TreeNode*,pair<bool,bool>>,int>dp;
    const int INF = 1e9;
    int solve(TreeNode* root,bool placed,bool paren_placed) {
        if(root==NULL) {
            if(placed) return INF;
            else return 0;
        }
        if(root->left==NULL&&root->right==NULL) {
            if(placed) {
                return 1;
            }
            else {
               if(paren_placed) return 0;
               else return INF;
            }
        }
        if(dp.find({root,{placed,paren_placed}})!=dp.end()) {
            return dp[{root,{placed,paren_placed}}];
        }

        if(placed) {
           return dp[{root,{placed,paren_placed}}] = 1 + min(solve(root->left,0,1),solve(root->left,1,1)) + min(solve(root->right,0,1),solve(root->right,1,1));
        }
        else {
           if(paren_placed) {
            return dp[{root,{placed,paren_placed}}] = min(solve(root->left,0,0),solve(root->left,1,0)) + min(solve(root->right,0,0),solve(root->right,1,0));
           }
        else {
        int left_takes = solve(root->left, 1, 0)
                        + min(solve(root->right, 0, 0), solve(root->right, 1, 0));

        int right_takes = solve(root->right, 1, 0)
                        + min(solve(root->left, 0, 0), solve(root->left, 1, 0));

        return dp[{root, {placed, paren_placed}}] = min(left_takes, right_takes);
        }
    }
        
    }
    int minCameraCover(TreeNode* root) {
        return min(solve(root,0,0),solve(root,1,0));
    }
};