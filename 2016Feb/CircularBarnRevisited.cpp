#include<bits/stdc++.h>
using namespace std;
int solve(vector<int>& v, int n, int k){
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(k+1, vector<int>(n, INT32_MAX)));
    vector<vector<int>> opt(n, vector<int>(k+1, INT32_MAX));
    dp[0][1][0]=0; opt[0][1]=0;
    for(int i=1;i<n;i++){
        for(int j=1;j<=k;j++){
            for(int pos=0; pos<i;pos++){
                if(dp[i-1][j][pos]!=INT32_MAX) dp[i][j][pos] = min(dp[i][j][pos], dp[i-1][j][pos]+((i-pos)*v[i]));
                opt[i][j]=min(opt[i][j], dp[i][j][pos]);
            }
            dp[i][j][i] = min(dp[i][j][i], opt[i-1][j-1]);
            opt[i][j]=min(opt[i][j], dp[i][j][i]);
        }
    }
    return opt[n-1][k];
}
int main(){
    freopen("cbarn2.in", "r", stdin);
    freopen("cbarn2.out", "w", stdout); 
    int n,k; cin>>n>>k;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    int ans = INT32_MAX;
    for(int i=0;i<n;i++){
        vector<int> cur(n);
        for(int j=0;j<n;j++) cur[(j+i)%n]=v[j];
        ans=min(ans, solve(cur,n,k));
    }
    cout<<ans<<'\n';
}