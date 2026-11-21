#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,m; cin>>n>>m;
    vector<vector<bool>> adj(n, vector<bool>(n,0));
    for(int i=0;i<m;i++){
        int a,b; cin>>a>>b; a--; b--;
        adj[a][b]=adj[b][a]=1;
    }
    vector<int> edg((1<<n),0), dp((1<<n), 1e9); 
    for(int mask=0;mask<(1<<n);mask++){
        int cnt=0;
        for(int a=0;a<n;a++){
            if(((mask>>a)&1))cnt++;
            for(int b=a+1;b<n;b++) if(((mask>>a)&1)&&((mask>>b)&1)) if(adj[a][b]==0) edg[mask]++;
        }
        dp[mask]=(((cnt)*(cnt-1))/2)-edg[mask];
    }
    for(int mask=0;mask<(1<<n);mask++){
        for(int maska=mask; maska; maska = (maska-1)&mask){
            dp[mask]=min(dp[mask], dp[maska]+dp[mask^maska]+(edg[mask]-edg[maska]-edg[mask^maska]));
        }
    }
    cout<<dp[(1<<n)-1];
}