#include<bits/stdc++.h>
using namespace std;

class Solution {
  public:
   vector<int> next_smaller(vector<int>& arr) {
       int n = arr.size();
       stack<int> st;
       vector<int> nse(n, -1);
       for (int i = n - 1; i >= 0; i--) {
           if (st.empty()) {
               nse[i] = n;
           } else if (arr[st.top()] >= arr[i]) { 
               while (!st.empty() && arr[st.top()] >= arr[i]) { 
                   st.pop();
               }
               if (st.empty()) {
                   nse[i] = n; 
               } else {
                   nse[i] = st.top();
               }
           } else {
               nse[i] = st.top();
           }
           st.push(i);
       }
       return nse;
   }

   vector<int> prev_smaller(vector<int>& arr) {
       int n = arr.size();
       stack<int> st;
       vector<int> pse(n, -1);
       for (int i = 0; i < n; i++) {
           if (st.empty()) {
               pse[i] = -1;
           } else if (arr[st.top()] >= arr[i]) {
               while (!st.empty() && arr[st.top()] >= arr[i]) { 
                   st.pop();
               }
               if (st.empty()) {
                   pse[i] = -1;
               } else {
                   pse[i] = st.top();
               }
           } else {
               pse[i] = st.top();
           }
           st.push(i);
       }
       return pse;
   }
    vector<int> maxOfMins(vector<int>& arr) {
        //  code here
        int n=arr.size();
        vector<int>nse=next_smaller(arr);
        vector<int>pse=prev_smaller(arr);
        vector<int>win_size(n,0);
        
        for(int i=0;i<n;i++){
            win_size[i]=nse[i]-pse[i]-1;
        }
        
        vector<int>ans(n,0);
        for(int i=0;i<n;i++){
            int len=win_size[i];
            ans[len-1]=max(ans[len-1],arr[i]);
        }
        
        for(int i=n-2;i>=0;i--){
            ans[i]=max(ans[i],ans[i+1]);
        }
        return ans;
    }
};