#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    vector<int>parent,rank;

    DisjointSet(int n){
        parent.resize(n+1);
        rank.resize(n+1);

        for(int i=0;i<=n;i++){
            parent[i]=i;
        }
    }

    int findUpar(int u){
        if(parent[u]==u) return u;

        return parent[u]=findUpar(parent[u]);
    }

    void unionByRank(int u,int v){
        int pu=findUpar(u);
        int pv=findUpar(v);

        if(pu==pv) return;

        if(rank[pu]<rank[pv]){
            parent[pu]=pv;
        }else if(rank[pu]>rank[pv]){
            parent[pv]=pu;
        }else{
            parent[pv]=pu;
            rank[pv]++;
        }
    }

    bool isConnected(int u,int v){
        return findUpar(u)==findUpar(v);
    }
};

class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n=edges.size();

        DisjointSet ds(n);

        for(int i=0;i<n;i++){
            int u=edges[i][0];
            int v=edges[i][1];
            if(ds.isConnected(u,v)) return {u,v};
            ds.unionByRank(u,v);
        }

    return {-1};
    }
};