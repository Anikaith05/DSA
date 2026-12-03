#include<bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int celebrity(vector<vector<int>>& mat) {
        // code here
        int n=mat.size();
        
        int top=0,bottom=n-1;
        
        while(top<bottom){
            if(mat[top][bottom]==1){
                top++;
            }else if(mat[bottom][top]==1){
                bottom--;
            }else{
                top++;
                bottom--;
            }
        }
        
        if(top!=bottom) return -1;
        
        for(int i=0;i<n;i++){
            if(i==top) continue;
            if(mat[i][top]==0||mat[top][i]==1){
                return -1;
            }
        }
        return top;
    }
};