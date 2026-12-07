#include<bits/stdc++.h>
using namespace std;


class Solution {
public:
    vector<int>seperate(string version){
        vector<int>version_num;
        int n=version.length();
        int i=0;
        int num=0;
        int trailing=0;
        while(i<n){
            if(version[i]=='.'){
                version_num.push_back(num);
                num=0;
                i++;
            }else if(trailing==0&&version[i]=='0'){
                i++;
            }
            else{
                trailing=1;
                num*=10;
                num+=version[i]-'0';
                i++;
            }
        }
        version_num.push_back(num);
        return version_num;
    }
    int compareVersion(string version1, string version2) {
        vector<int>version1_nums=seperate(version1);
        vector<int>version2_nums=seperate(version2);

        int n=version1_nums.size();
        int m=version2_nums.size();

        if(n>m){
            for(int i=0;i<n-m;i++){
                version2_nums.push_back(0);
            }
        }else if(m>n){
            for(int i=0;i<m-n;i++){
                version1_nums.push_back(0);
            }
        }

        for(int i=0;i<max(n,m);i++){
            if(version1_nums[i]==version2_nums[i]){
                continue;
            }else if(version1_nums[i]<version2_nums[i]){
                return  -1;
            }else if(version1_nums[i]>version2_nums[i]){
                return 1;
            }
        }
    return 0;
    }
};