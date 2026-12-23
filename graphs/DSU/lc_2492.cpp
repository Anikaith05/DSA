#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    vector<int>parent,rank;

    DisjointSet(int n){
        parent.resize(n+1);
        rank.resize(n+1,1);

        for(int i=0;i<=n;i++){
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

    bool isConnected(int u,int v){
        return findUpar(u)==findUpar(v);
    }
};
class Solution {
public:
    int minScore(int n, vector<vector<int>>& roads) {
        int r=roads.size();

        DisjointSet ds(n);

        for(int i=0;i<r;i++){
            ds.unionByrank(roads[i][0],roads[i][1]);
        }

        int min_dist=INT_MAX;
        for(int i=0;i<r;i++){
            if(ds.findUpar(roads[i][0])==ds.findUpar(1)){
                min_dist=min(min_dist,roads[i][2]);
            }
        }
        return min_dist;
    }
};