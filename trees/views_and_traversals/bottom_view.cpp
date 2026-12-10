#include<bits/stdc++.h>
using namespace std;

/*
Definition for Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution {
  public:
    
    
    vector<int> bottomView(Node *root) {
        if(root==NULL){
            return {-1};
        }
        vector<int>answer;
        map<int,int>node_dist;
        queue<pair<Node*,int>>q;
        q.push({root,0});
        while(!q.empty()){
            int len=q.size();
            
            for(int i=0;i<len;i++){
                Node*curr=q.front().first;
                int dist=q.front().second;
                q.pop();
                
                node_dist[dist]=curr->data;
                if(curr->left) q.push({curr->left,dist-1});
                if(curr->right) q.push({curr->right,dist+1});
            }
        }
        for(auto it:node_dist){
            answer.push_back(it.second);
        }
        
        return answer;
    }
};