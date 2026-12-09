#include<bits/stdc++.h>
using namespace std;

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int data;
 *     TreeNode *left;
 *     TreeNode *right;
 *      TreeNode(int val) : data(val) , left(nullptr) , right(nullptr) {}
 * };
 **/

class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        //your code goes here
        vector<int>answer;
        queue<TreeNode*>q;
        q.push(root);
        while(!q.empty()){
            int len=q.size();

            for(int i=0;i<len;i++){
                TreeNode*node=q.front();
                if(i==len-1){
                    answer.push_back(node->data);
                }
                q.pop();
                if(node->left)q.push(node->left);
                if(node->right)q.push(node->right);
            }
        }
        return answer;
    }
};