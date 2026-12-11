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
    int depth(TreeNode*curr,bool& isbalanced){
        if(curr==nullptr) return 0;

        int l=depth(curr->left,isbalanced);
        int r=depth(curr->right,isbalanced);
        if(abs(l-r)>1) isbalanced=false;

        return 1+max(l,r);
    }
    bool isBalanced(TreeNode* root) {
        bool isbalanced=true;

        depth(root,isbalanced);

        return isbalanced;   
    }
};