#include<bits/stdc++.h>
using namespace std;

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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        if(root==nullptr) return {};
        vector<vector<int>>answer;
        bool order=true;

        queue<TreeNode*>q;
        q.push(root);

        while(!q.empty()){
            int len=q.size();
            vector<int>level;

            for(int i=0;i<len;i++){
                TreeNode*curr=q.front();
                q.pop();

                if(curr->left) q.push(curr->left);
                if(curr->right) q.push(curr->right);

                level.push_back(curr->val);
            }
            if(order==true) answer.push_back(level);
            if(order==false){
                reverse(level.begin(),level.end());
                answer.push_back(level);
            }
            order=!order;
        }
        return answer;      
    }
};