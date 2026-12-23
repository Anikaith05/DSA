#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    vector<int>parent,rank;

    DisjointSet(int n){
        parent.resize(n);
        rank.resize(n);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
    }

    void unionByrank(int u,int v){
        int pu=findUpar(u);
        int pv=findUpar(v);

        if(pu==pv) return;

        if(rank[pu]<rank[pv]){
            parent[pu]=pv;
        }else if(rank[pu]>rank[pv]){
            parent[pv]=pu;
        }else{
            parent[pv]=pu;
            rank[pu]++;
        }
    }

    int findUpar(int u){
        if(parent[u]==u) return u;

        return parent[u]=findUpar(parent[u]);
    }
};
class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        DisjointSet ds(n);

        int e=edges.size();
        unordered_map<int,int>edge_mp;
        unordered_map<int,int>node_mp;

        for(int i=0;i<e;i++){
            int u=edges[i][0];
            int v=edges[i][1];

            ds.unionByrank(u,v);
        }
        for(int i=0;i<e;i++){
            edge_mp[ds.findUpar(edges[i][0])]++;
        }

        for(int i=0;i<n;i++){
            node_mp[ds.findUpar(i)]++;
        }
            int count=0;
        for(auto it:node_mp){
             int k=it.second;
             if(edge_mp[it.first]==(k*(k-1))/2){
                count++;
             }
        }
        return count;
    }
};