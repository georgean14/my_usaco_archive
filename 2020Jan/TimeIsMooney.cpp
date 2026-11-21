#include<bits/stdc++.h>
using namespace std;
using ll =long long;
int main(){
    freopen("time.in","r", stdin);
    freopen("time.out","w", stdout);
    int n,m,c; cin>>n>>m>>c;
    int maxT=1001;
    vector<int> v(n);
    for(int i=0;i<n;i++) cin>>v[i];
    vector<vector<int>> adj(n);
    for(int i=0;i<m;i++) {
        int a,b; cin>>a>>b; a--;b--;
        adj[a].push_back(b);
    }
    vector<vector<ll>> dp(n, vector<ll>(maxT+1,0));
    ll ans=0;
    queue<pair<int,int>> q; q.push({0,0});
    while(!q.empty()){
        pair<int,int> x=q.front();q.pop();
        if(x.first==0)ans=max(ans,dp[x.first][x.second]-c*x.second*x.second);
        if(x.second==maxT)continue;
        for(auto e: adj[x.first]){
            if(dp[x.first][x.second]+v[e]>dp[e][x.second+1]) q.push({e,x.second+1});
            dp[e][x.second+1]=max(dp[e][x.second+1], dp[x.first][x.second]+v[e]);
        }
    }
    cout<<ans<<'\n';
}