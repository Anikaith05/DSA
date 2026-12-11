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

class Solution{
	public:
		vector<vector<int>> treeTraversal(TreeNode* root){
			vector<vector<int>>answer;
            vector<int>preorder;
            vector<int>inorder;
            vector<int>postorder;

            TreeNode*curr=root;
           
            stack<pair<TreeNode*,int>>st;
            st.push({root,1});
           while(!st.empty()){
                TreeNode*curr=st.top().first;
                int num=st.top().second;
                st.pop();
                if(num==1){
                    preorder.push_back(curr->data);
                    st.push({curr,num+1});
                    if(curr->left) st.push({curr->left,1});
                }else if(num==2){
                    inorder.push_back(curr->data);
                    st.push({curr,num+1});
                    if(curr->right) st.push({curr->right,1});
                }else{
                    postorder.push_back(curr->data);
                }
           }
           answer.push_back(inorder);
           answer.push_back(preorder);
           answer.push_back(postorder);
           return answer;
		}
};