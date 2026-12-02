#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct orange{
        int i;
        int j;
    };
    int orangesRotting(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();

        queue<struct orange> q;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==2){
                    struct orange a;
                    a.i=i;
                    a.j=j;
                    q.push(a);
                }
            }
        }

        int time=0;
        while(!q.empty()){
            int s=q.size();
            for(int i=0;i<s;i++){
                struct orange item=q.front();
                q.pop();

                if(item.i+1<m&&grid[item.i+1][item.j]!=0&&grid[item.i+1][item.j]!=2){
                    grid[item.i+1][item.j]=2;
                    struct orange n;
                    n.i=item.i+1;
                    n.j=item.j;
                    q.push(n);
                }
                if(item.i-1>=0&&grid[item.i-1][item.j]!=0&&grid[item.i-1][item.j]!=2){
                    grid[item.i-1][item.j]=2;
                    struct orange n;
                    n.i=item.i-1;
                    n.j=item.j;
                    q.push(n);
                }
                if(item.j+1<n&&grid[item.i][item.j+1]!=0&&grid[item.i][item.j+1]!=2){
                    grid[item.i][item.j+1]=2;
                    struct orange n;
                    n.i=item.i;
                    n.j=item.j+1;
                    q.push(n);
                }
                if(item.j-1>=0&&grid[item.i][item.j-1]!=0&&grid[item.i][item.j-1]!=2){
                    grid[item.i][item.j-1]=2;
                    struct orange n;
                    n.i=item.i;
                    n.j=item.j-1;
                    q.push(n);
                }
            }
            if(!q.empty()){
                time++;
            }
        }

        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==1){
                    return -1;
                }
            }
        }

        return time;
    }
};