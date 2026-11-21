#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    int n,m,c,k; ll r; cin>>n>>m>>c>>r>>k;
    vector<vector<pair<int,ll>>> adj(n);
    for(int i=0;i<m;i++){
        int a,b; ll d; cin>>a>>b>>d;
        adj[a-1].push_back({b-1, d});
        adj[b-1].push_back({a-1, d});
    }
    vector<set<int>> ans(n);
    priority_queue<pair<ll, pair<int,int>>, vector<pair<ll, pair<int,int>>>, greater<pair<ll, pair<int,int>>>> pq; // (dist, (node, source_node))
    for(int i=0;i<c;i++) {pq.push({0, {i,i}}); }
    while(!pq.empty()){
        ll dist = pq.top().first; pair<int,int> x = pq.top().second; pq.pop();
        if(dist>r)continue;
        if(ans[x.first].size()==k)continue;
        if(ans[x.first].find(x.second)!=ans[x.first].end()) continue;
        ans[x.first].insert(x.second);
        for(auto e: adj[x.first]){
            if(ans[e.first].find(x.second)!=ans[e.first].end() || (ans[e.first].size()==k) || (dist+e.second>r))continue;
            pq.push({e.second+dist, {e.first, x.second}});
        }
    }
    vector<int> fans;
    for(int i=c;i<n;i++) if(ans[i].size()==k) fans.push_back(i);
    cout<<fans.size()<<'\n';
    for(auto e: fans)cout<<e+1<<"\n";
}