#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("248.in", "r",stdin);
    freopen("248.out", "w",stdout);
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(n,vector<int>(2, 0)));
    for(int i=0;i<n;i++)dp[i][i][1]=v[i];
    for(int len=1;len<n;len++){
        for(int i=0;(i+len)<n;i++){
            int j=i+len;
            for(int idx=i;idx<j;idx++){
                if(dp[i][idx][1]==dp[idx+1][j][1]) dp[i][j][1]=max(dp[i][j][1], dp[i][idx][1]+1);
                dp[i][j][0]=max(dp[i][j][0], max(dp[i][idx][1], dp[idx+1][j][1]));
                dp[i][j][0]=max(dp[i][j][0], max(dp[i][idx][0], dp[idx+1][j][1]));
                dp[i][j][0]=max(dp[i][j][0], max(dp[i][idx][1], dp[idx+1][j][0]));
                dp[i][j][0]=max(dp[i][j][0], max(dp[i][idx][0], dp[idx+1][j][0]));
            }
        }
    }
    cout<<max(dp[0][n-1][0], dp[0][n-1][1])<<'\n';
}