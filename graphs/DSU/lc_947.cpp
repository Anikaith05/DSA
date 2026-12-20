#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    vector<int>parent;
    vector<int>size;

    DisjointSet(int n){
        parent.resize(n);
        size.resize(n,1);

        for(int i=0;i<n;i++){
            parent[i]=i;
        }
    }

    int findUpar(int u){
        if(parent[u]==u) return u;

        return parent[u]=findUpar(parent[u]);
    }

    void unionBysize(int u,int v){
        int pu=findUpar(u);
        int pv=findUpar(v);

        if(pu==pv) return;

        if(size[pu]<size[pv]){
            parent[pu]=pv;
            size[pv]+=size[pu];
        }else{
            parent[pv]=pu;
            size[pu]+=size[pv];
        }
    }

    bool isConnected(int u,int v){
        return findUpar(u)==findUpar(v);
    }
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        int n=stones.size();
        vector<vector<int>>edges;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                if(stones[i][0]==stones[j][0]||stones[i][1]==stones[j][1]){
                    edges.push_back({i,j});
                }
            }
        }
        
        int len=edges.size();
        DisjointSet ds(n);
        for(int i=0;i<len;i++){
            int u=edges[i][0];
            int v=edges[i][1];
            ds.unionBysize(u,v);
        }

        int totalCount=0;
        for(int i=0;i<n;i++){
            if(ds.parent[i]==i){
            totalCount+=ds.size[i]-1;
            }
        }

        return totalCount;
    }
};