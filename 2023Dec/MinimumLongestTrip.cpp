#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int n,m;
vector<vector<pair<int,int>>> backw,adj;
vector<set<pair<int,int>>> forw;
vector<ll> edge,edgeD;
vector<int> vis,order;
struct four{ll a,b,c,d;};
bool csort(four a, four b){
    if(a.b==b.b) return a.c<b.c;
    return a.b<b.b;
}
void topo(){
    queue<int> q;
    vector<int> inDeg(n,0);
    for(int i=0;i<n;i++) inDeg[i] = forw[i].size();
    for(int i=0;i<n;i++) if(forw[i].size()==0) { q.push(i); }
    while(!q.empty()){
        int x=q.front();
        order.push_back(x);
        q.pop();
        for(auto e: backw[x]){
            inDeg[e.first]--;
            if(inDeg[e.first]==0) q.push(e.first);
        }
    }
    vector<int> dp(n,0);
    for(int i=0;i<n;i++){
        for(auto e: backw[order[i]]){
            if(dp[order[i]]+1>dp[e.first]){
                dp[e.first]=dp[order[i]]+1;
                edgeD[e.second]=dp[order[i]]+1;
            }else if(dp[order[i]]+1==dp[e.first]){
                edgeD[e.second]=dp[order[i]]+1;
            }
        }
    }
    vis=dp;
}
void bfs(){
    vector<pair<int,ll>> rank(n,{-1,0});
    for(int i=0;i<n;i++) if(forw[i].size()==0)rank[i]={i,0};
    map<int, vector<int>> dist;
    for(int i=0;i<n;i++) dist[vis[i]].push_back(i);
    for(auto ee: dist){
        if(ee.first==0) continue;
        vector<four> t;
        for(auto e : ee.second){
            ll t_rank=1e9+5, t_val;
            ll smallest=1e9+5;
            for(auto x : forw[e]){
                if(edgeD[x.second]!=vis[e]) continue;
                smallest=min(smallest, edge[x.second]);
            }
            for(auto x : forw[e]){
                if(edgeD[x.second]!=vis[e]) continue;
                if(edge[x.second]!=smallest)continue;
                if(rank[x.first].first<t_rank){
                    t_rank = rank[x.first].first;
                    t_val = rank[x.first].second;
                }
            }
            t.push_back({e, smallest, t_rank, t_val});
        }
        sort(t.begin(),t.end(),csort);
        int r=0;
        for(four f: t){
            rank[f.a]={r, f.d+f.b};
            r++;
        }
    }
    for(int i=0;i<n;i++){
        cout<<vis[i]<<" "<<rank[i].second<<'\n';
    }
}
int main(){
    cin>>n>>m;
    backw.resize(n); adj.resize(n);
    forw.resize(n);
    edge.resize(m); edgeD.resize(m);
    for(int i=0;i<m;i++){
        int x,y,z; cin>>x>>y>>z; x--; y--;
        adj[x].push_back({y,i});
        adj[y].push_back({x,i});
        forw[x].insert({y,i});
        backw[y].push_back({x,i});
        edge[i]=z;
    }
    vis.resize(n,-1);
    topo();
    bfs();
}