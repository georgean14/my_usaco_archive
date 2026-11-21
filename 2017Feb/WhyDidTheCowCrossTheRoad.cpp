#include<bits/stdc++.h>

using namespace std;

using ll = long long;

void doStuff(int n, int t,vector<vector<int>>& v, vector<vector<ll>>& dp, priority_queue<pair<ll, pair<int,int>>, vector<pair<ll,pair<int,int>>>, greater<pair<ll,pair<int,int>>>>& pq, int x, int y, int x1, int y1){
    if(x1<n && y1<n && x1>=0 && y1>=0 && dp[x1][y1]>dp[x][y]+(3ll*(ll)t)+(ll)v[x1][y1]){
        dp[x1][y1] = dp[x][y]+3*t+v[x1][y1];
        pq.push({dp[x1][y1], {x1, y1}});
    }
}
int main(){
    freopen("visitfj.in", "r", stdin);
    freopen("visitfj.out", "w", stdout);
    int n,t; cin>>n>>t;
    vector<vector<int>> v(n, vector<int>(n));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) cin>>v[i][j];
    vector<vector<ll>> dp(n, vector<ll>(n, 1e18));
    dp[0][0]=0;
    priority_queue<pair<ll, pair<int,int>>, vector<pair<ll,pair<int,int>>>, greater<pair<ll,pair<int,int>>>> pq;
    pq.push({0ll, {0,0}});
    while(!pq.empty()){
        pair<int,int> point = pq.top().second;
        ll cdist = pq.top().first;
        pq.pop();
        if(cdist!=dp[point.first][point.second]) continue;

        doStuff(n,t,v,dp,pq,point.first, point.second, point.first+3, point.second);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first-3, point.second);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first, point.second+3);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first, point.second-3);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first+1, point.second+2);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first+2, point.second+1);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first+1, point.second-2);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first+2, point.second-1);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first-1, point.second+2);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first-2, point.second+1);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first-2, point.second-1);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first-1, point.second-2);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first+1, point.second);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first-1, point.second);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first, point.second+1);
        doStuff(n,t,v,dp,pq,point.first, point.second, point.first, point.second-1);
    }
    ll ans=1e18;
    ans=min(ans, dp[n-1][n-1]);
    ans=min(ans, dp[n-1][n-2]+(ll)t);
    ans=min(ans, dp[n-1][n-3]+2ll*(ll)t);
    ans=min(ans, dp[n-2][n-1]+(ll)t);
    ans=min(ans, dp[n-3][n-1]+2ll*(ll)t);
    ans=min(ans, dp[n-2][n-2]+2ll*(ll)t);
    cout<<ans<<'\n';
}