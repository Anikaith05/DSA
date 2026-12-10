#include<bits/stdc++.h>
using namespace std;

/* 
class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
}; */

class Solution {
  public:
    vector<int> topView(Node *root) {
        vector<int>answer;
        
        map<int,vector<int>>node_dist;
        
        queue<pair<Node*,int>>q;
        
        q.push({root,0});
        while(!q.empty()){
            int len=q.size();
            
            for(int i=0;i<len;i++){
                Node*curr=q.front().first;
                int dist=q.front().second;
                
                q.pop();
                
                node_dist[dist].push_back(curr->data);
                
                if(curr->left) q.push({curr->left,dist-1});
                if(curr->right) q.push({curr->right,dist+1});
            }
        }
        
        for(auto it:node_dist){
            answer.push_back(it.second[0]);
        }
        return answer;
    }
};