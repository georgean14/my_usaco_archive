#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct e{ll a, c; int i; };
bool csort(e a, e b){ return a.a<b.a; }
void solve(int x, int a, int b, int c, int i, vector<vector<ll>>& dp,vector<vector<ll>>& change){
    dp[x][i]=min(dp[x][i], change[a][i]+dp[b][2*i]+dp[c][2*i+1]);
    dp[x][i]=min(dp[x][i], change[a][i]+dp[b][2*i+1]+dp[c][2*i]);
    dp[x][i]=min(dp[x][i], dp[a][2*i]+change[b][i]+dp[c][2*i+1]);
    dp[x][i]=min(dp[x][i], dp[a][2*i]+dp[b][2*i+1]+change[c][i]);
    dp[x][i]=min(dp[x][i], dp[a][2*i+1]+change[b][i]+dp[c][2*i]);
    dp[x][i]=min(dp[x][i], dp[a][2*i+1]+dp[b][2*i]+change[c][i]);
}
int main(){
    int n; cin>>n;
    vector<e> v{{-1,-1,-1}};
    for(int i=0;i<n;i++) { ll a,b; cin>>a>>b; v.push_back({a,b,i+1}); }
    int q; cin>>q;
    vector<pair<ll,int>> queries;
    for(int i=0;i<q;i++){ ll x; cin>>x; queries.push_back({x,i}); }
    sort(queries.begin(),queries.end());
    vector<vector<ll>> dp(3, vector<ll>(n+1,INT64_MAX)), change(3, vector<ll>(n+1,INT64_MAX));
    ll x = queries[0].first;
    for(int i=1;i<=n;i++){
        if(v[i].a==x){ change[0][i]=v[i].c; change[1][i]=0; change[2][i]=v[i].c; }
        if(v[i].a<x) { change[0][i]=0; change[1][i]=v[i].c; change[2][i]=v[i].c; }
        if(v[i].a>x) { change[0][i]=v[i].c; change[1][i]=v[i].c; change[2][i]=0; }
    }
    for(int i=n;i>0;i--){
        if(2*i>n){ // leaf node
            dp[0][i]=change[0][i];
            dp[1][i]=change[1][i];
            dp[2][i]=change[2][i];
        }else{
            dp[0][i]=dp[1][i]=dp[2][i]=INT64_MAX;
            solve(1,0,1,2,i,dp,change);
            solve(1,1,1,2,i,dp,change);
            solve(1,1,1,1,i,dp,change);
            solve(1,0,1,1,i,dp,change);
            solve(0,0,0,0,i,dp,change);
            solve(0,0,0,1,i,dp,change);
            solve(0,0,0,2,i,dp,change);
            solve(2,2,2,2,i,dp,change);
            solve(2,0,2,2,i,dp,change);
            solve(2,1,2,2,i,dp,change);
        }
    }

    vector<ll> ans(q,-1);
    ans[queries[0].second]=dp[1][1];

    vector<e> _v=v;
    sort(v.begin(),v.end(),csort);
    int idx=1;
    while(idx<v.size() && v[idx].a<queries[0].first)idx++;

    for(int qq=1;qq<q;qq++){
        ll prev=queries[qq-1].first, cur=queries[qq].first;
        if(prev==cur) {
            ans[queries[qq].second] = dp[1][1];
            continue;
        }
        priority_queue<int> pq;
        while(idx<v.size()&&v[idx].a==prev) { pq.push(v[idx].i); idx++; }
        while(idx<v.size()&&v[idx].a<cur) { pq.push(v[idx].i); idx++; }
        int j = idx;
        while(j<v.size()&&v[j].a==cur) { pq.push(v[j].i); j++; }
        x=queries[qq].first;
        int last=-1;
        while(!pq.empty()){
            int i=pq.top(); pq.pop();
            if(i==last || i>v.size()){ continue; } last=i;
            if(_v[i].a==x){ change[0][i]=_v[i].c; change[1][i]=0; change[2][i]=_v[i].c; }
            if(_v[i].a<x) { change[0][i]=0; change[1][i]=_v[i].c; change[2][i]=_v[i].c; }
            if(_v[i].a>x) { change[0][i]=_v[i].c; change[1][i]=_v[i].c; change[2][i]=0; }
            if(2*i>n){
                dp[0][i]=change[0][i];
                dp[1][i]=change[1][i];
                dp[2][i]=change[2][i];
            }else{
                dp[0][i]=dp[1][i]=dp[2][i]=INT64_MAX;
                solve(1,0,1,2,i,dp,change);
                solve(1,1,1,2,i,dp,change);
                solve(1,1,1,1,i,dp,change);
                solve(1,0,1,1,i,dp,change);
                solve(0,0,0,0,i,dp,change);
                solve(0,0,0,1,i,dp,change);
                solve(0,0,0,2,i,dp,change);
                solve(2,2,2,2,i,dp,change);
                solve(2,0,2,2,i,dp,change);
                solve(2,1,2,2,i,dp,change);
            }
            if((i/2)!=0) pq.push(i/2);
        }
        ans[queries[qq].second]=dp[1][1];
    }
    for(auto e: ans)cout<<e<<'\n';
}