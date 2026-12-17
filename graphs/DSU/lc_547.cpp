#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    vector<int> parent,rank;

    DisjointSet(int n){
        parent.resize(n+1);
        rank.resize(n+1);

        for(int i=0;i<=n;i++){
            parent[i]=i;
        }
    }

    int findUPar(int node){
        if(node==parent[node]) return node;

        return parent[node]=findUPar(parent[node]);
    }

    void unionByRank(int u,int v){
        int pu=findUPar(u);
        int pv=findUPar(v);

        if(pu==pv) return;

        if(rank[pu]<rank[pv]){
            parent[pv]=pu;
        }else if(rank[pu]>rank[pv]){
            parent[pu]=pv;
        }else{
            parent[pu]=pv;
            rank[pu]++;
        }
    }

    bool isConnected(int u,int v){
        return findUPar(u)==findUPar(v);
    }
};

class Solution {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n=isConnected.size();

        DisjointSet ds(n);

        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(isConnected[i][j]){
                    ds.unionByRank(i+1,j+1);
                }
            }
        }
        int count=0;

        for(int i=1;i<=n;i++){
            if(ds.parent[i]==i){
                count++;
            }
        }
        return count;
    }
};