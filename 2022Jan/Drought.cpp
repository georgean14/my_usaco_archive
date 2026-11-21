#include<bits/stdc++.h>
using namespace std;
const int mod = 1e9+7;
int solve(vector<int>& v, int n){
    int maxH=1001;
    vector<vector<int>> dp(n, vector<int>(maxH,0)), psum(n, vector<int>(maxH,0));
    for(int i=0;i<=v[0];i++) dp[0][i]=1;
    psum[0][0]=dp[0][0];
    for(int i=1;i<maxH;i++) psum[0][i]=psum[0][i-1]+dp[0][i];
    for(int i=1;i<n;i++){
        for(int j=0;j<=maxH;j++){
            if((v[i]-j)>=0) dp[i][j]=psum[i-1][v[i]-j];
            if(j==0) psum[i][0]=dp[i][0];
            else { psum[i][j]=psum[i][j-1]+dp[i][j]; psum[i][j]%=mod; }
        }
    }
    return dp[n-1][0];
}
int main(){
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    if(n%2==0) cout<<solve(v, n)<<'\n';
    else{
        int ans=0; bool yes=1;
        while(yes){
            ans+=solve(v,n); ans%=mod;
            for(int i=0;i<n;i++) { v[i]--; if(v[i]<0){ yes=false; break; } }
        }
        cout<<ans<<'\n';
    }
}