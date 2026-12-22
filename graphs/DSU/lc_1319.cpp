#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    vector<int>parent,rank;

    DisjointSet(int n){
        parent.resize(n);
        rank.resize(n,0);

        for(int i=0;i<n;i++){
            parent[i]=i;
        }

    }

    int findUpar(int u){
        if(parent[u]==u) return u;

        return parent[u]=findUpar(parent[u]);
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

    int isConnected(int u,int v){
        return findUpar(u)==findUpar(v);
    }
};


class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        int notConnected=0;
        int Connected=0;

        int len=connections.size();
        DisjointSet ds(n);

        for(int i=0;i<len;i++){
            int u=connections[i][0];
            int v=connections[i][1];

            if(ds.isConnected(u,v)){
                Connected++;
                continue;
            }
            ds.unionByrank(u,v);
        }
        for(int i=0;i<n;i++){
            if(ds.parent[i]==i){
                notConnected++;
            }
        }
        notConnected--;
        if(Connected>=notConnected){
            return notConnected;
        }else{
            return -1;
        }
    }
};