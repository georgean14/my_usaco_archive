#include<bits/stdc++.h>
using namespace std;
using ll = long long;
#define mp(a,b) make_pair(a,b)
void dfs(int x, vector<set<int>>& adj, vector<pair<ll,ll>>& v, vector<bool>& vis, ll& ans){
    vis[x]=true;
    if(adj[x].size()==0) return;
    int next = *adj[x].begin();
    if(next==x){ ans+=(v[x].second/2); return; }
    ans+=min(v[x].second, v[next].second);
    adj[next].erase(x);
    v[next].second-=min(v[x].second, v[next].second);
    v[x].second-=min(v[x].second, v[next].second);
    dfs(next, adj, v, vis,ans);
}
int main(){
    ll ans=0;
    int n; ll a,b; cin>>n>>a>>b;
    map<ll,pair<ll,int>> m;
    vector<pair<ll,ll>> v; // pair<val, amt>
    for(int i=0;i<n;i++){
        ll x,y; cin>>x>>y;
        m[y]=mp(x,i);
        v.push_back(mp(y,x));
    }
    vector<set<int>> adj(v.size());
    for(int i=0;i<v.size();i++){
        ll t1 = a-v[i].first;
        ll t2 = b-v[i].first;
        if(m.find(t1)!=m.end()){
            adj[m[t1].second].insert(i);
            adj[i].insert(m[t1].second);
        }
        if(m.find(t2)!=m.end()){
            adj[m[t2].second].insert(i);
            adj[i].insert(m[t2].second);
        }
    }
    vector<bool> vis(v.size(),false);
    for(int i=0;i<v.size();i++){
        if(vis[i])continue;
        if(adj[i].size()==0){vis[i]=true; continue;}
        else if(adj[i].size()==1) dfs(i, adj, v, vis,ans);
    }
    cout<<ans<<'\n';
}