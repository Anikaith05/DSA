#include<bits/stdc++.h>
using namespace std;

/* Structure of a Binary Tree node
class Node {
  public:
    int data;
    Node* left, *right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    bool isLeaf(Node*curr){
        if(curr->left==NULL&&curr->right==NULL){
            return true;
        }
        return false;
    }
    
    void left_traversal(Node*curr,vector<int>&answer){
        while(curr){
            if(!isLeaf(curr)) answer.push_back(curr->data);
            if(curr->left){
                curr=curr->left;
            }else{
                curr=curr->right;
            }
        }
    }
    
    void leaf_traversal(Node* curr,vector<int>&answer){
        if(curr==NULL) return;
        
        if(isLeaf(curr)) answer.push_back(curr->data);
    
        if(curr->left) leaf_traversal(curr->left,answer);
        if(curr->right) leaf_traversal(curr->right,answer);
    }
    
    void right_traversal(Node* curr,vector<int>&answer){
        vector<int>temp;
        while(curr){
            if(!isLeaf(curr)) temp.push_back(curr->data);
            if(curr->right){
                curr=curr->right;
            }else{
                curr=curr->left;
            }
        }
        for(int i=temp.size()-1;i>=0;i--){
            answer.push_back(temp[i]);
        }
    }
    
    vector<int> boundaryTraversal(Node *root) {
        // code here
        vector<int>answer;
        
        if(!isLeaf(root)) answer.push_back(root->data);
        
        left_traversal(root->left,answer);
        leaf_traversal(root,answer);
        right_traversal(root->right,answer);
        
        return answer;
    }
};