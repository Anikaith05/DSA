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
    int calc_max_path(TreeNode* curr,int &maxi){
        if(curr==NULL) return 0;

        int left=max(0,calc_max_path(curr->left,maxi));
        int right=max(0,calc_max_path(curr->right,maxi));

        maxi=max(maxi,left+right+curr->val);
        return curr->val+max(left,right);
    }
    int maxPathSum(TreeNode* root) {
        int maxi=INT_MIN;

        calc_max_path(root,maxi);
        return maxi;
    }
};