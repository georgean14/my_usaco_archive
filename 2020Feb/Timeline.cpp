#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("timeline.in","r", stdin);
    freopen("timeline.out","w", stdout);
    int n,m,c; cin>>n>>m>>c;
    vector<int> v(n), ans,topo, indeg(n,0);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<vector<pair<int,int>>> adj(n), _adj(n);
    for(int i=0;i<c;i++){
        int a,b,x; cin>>a>>b>>x;
        adj[a-1].push_back(make_pair(b-1, x));
        _adj[b-1].push_back(make_pair(a-1, x));
    }
    queue<int> q;
    for(int i=0;i<n;i++) for(auto e : adj[i]) indeg[e.first]++;
    for(int i=0;i<n;i++) if(indeg[i]==0)q.push(i);
    while(!q.empty()){
        int elem = q.front(); q.pop();
        topo.push_back(elem);
        for(auto next : adj[elem])if(--indeg[next.first]==0) q.push(next.first);
    }
    ans=v;
    for(auto i : topo) for(auto prev : _adj[i]) ans[i]=max(ans[i], ans[prev.first]+prev.second);
    for(auto e: ans)cout<<e<<'\n';
}
