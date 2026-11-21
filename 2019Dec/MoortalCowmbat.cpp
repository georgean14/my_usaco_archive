#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("cowmbat.in", "r", stdin);
    freopen("cowmbat.out", "w", stdout);
    int n,m,k; string s; 
    cin>>n>>m>>k>>s;
    vector<int> v;
    for(char c : s)v.push_back(c-'a');
    vector<vector<int>> adj(m, vector<int>(m));
    for(int i=0;i<m;i++) for(int j=0;j<m;j++) cin>>adj[i][j];
    for(int ki=0;ki<m;ki++) {
        for(int i=0;i<m;i++) {
            for(int j=0;j<m;j++) {
                if(adj[i][ki]+adj[ki][j]<adj[i][j]) {
                    adj[i][j] = adj[i][ki]+adj[ki][j];
                }
            }
        }
    }
    vector<int> psum[m];
    for(int c = 0; c<m; c++){
        vector<int> t(n+1,0);   
        for(int i=0;i<n;i++) t[i+1]=t[i]+adj[v[i]][c];
        psum[c]=t;
    }
    vector<int> dp(n+1,1e9);
    dp[0]=0;
    int vmin[m];
    for(int i=0;i<m;i++) vmin[i]= dp[0] +psum[i][k]-psum[i][0];
    for(int i=k;i<=n;i++){
        int t=INT32_MAX;
        for(int j=0;j<m;j++) t=min(t, vmin[j]);
        dp[i]=t;
        for(int j=0;j<m;j++){
            vmin[j] = min(vmin[j]+adj[v[i]][j], dp[i-k+1]+(psum[j][i+1]-psum[j][i-k+1]));
        }
    }
    cout<<dp[n]<<'\n';
}