#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,t; cin>>n;
    vector<int> v;
    for(int i=0;i<n;i++) { cin>>t; if(v.size()==0 || t!=v.back()) v.push_back(t); }
    n=v.size();
    vector<vector<int>> dp(n, vector<int>(n,1e5));
    for(int i=0;i<n;i++) dp[i][i]=1;
    for(int len=1;len<=n;len++){
        for(int i=0;(i+len-1)<n;i++){
            int j=i+len-1, z=0;
            if(v[i]==v[j])z--;
            for(int k=i;k<j;k++) dp[i][j]=min(dp[i][j], dp[i][k]+dp[k+1][j]+z);
        }
    }
    cout<<dp[0][n-1]<<'\n';
}