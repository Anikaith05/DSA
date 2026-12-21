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
    bool equationsPossible(vector<string>& equations) {
        int n=equations.size();
        DisjointSet ds(26);
        for(int i=0;i<n;i++){
            if(equations[i][0]==equations[i][3]) continue;
            if(equations[i][1]=='='){
            ds.unionByrank(equations[i][0]-'a',equations[i][3]-'a');
            }
        }

        for(int i=0;i<n;i++){
            if(equations[i][1]=='!'){
                if(ds.isConnected(equations[i][0]-'a',equations[i][3]-'a')){
                    return false;
                }
            }
        }
    return true;
    }
};