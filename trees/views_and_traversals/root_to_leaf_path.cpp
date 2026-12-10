#include<bits/stdc++.h>
using namespace std;

/* Definition for Node
class Node {
  public:
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    void inorder(Node*curr,vector<int>path,vector<vector<int>>&answer){
        if(!curr->left&&!curr->right){
            path.push_back(curr->data);
            answer.push_back(path);
            return;
        }
        path.push_back(curr->data);
        if(curr->left) inorder(curr->left,path,answer);
        if(curr->right) inorder(curr->right,path,answer);
    }
    vector<vector<int>> paths(Node* root) {
        // code here
        vector<vector<int>>answer;
        vector<int>path;
        inorder(root,path,answer);
        return answer;
    }
};