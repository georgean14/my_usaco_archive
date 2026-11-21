#include<bits/stdc++.h>
using namespace std;
#define mp(a,b) make_pair(a,b)
void dfs(int i, vector<int>& ans, vector<vector<int>>& adj, int v){
    if(ans[i]==-1) ans[i]=v;
    if(v>ans[i])ans[i]=v;
    for(auto e: adj[i]) if(ans[e]==-1) dfs(e, ans, adj, v);
}
int main(){
    int n,q; cin>>n>>q;
    vector<pair<char,pair<int,int>>> v;
    map<int, pair<int,int>> roads;
    set<int> existingRoads;
    vector<bool> activated(n, true);
    int rcount=0;
    for(int i=0;i<q;i++){
        char c; cin>>c;
        if(c=='A'){
            int x,y; cin>>x>>y;
            x--; y--;
            v.push_back(mp(c, mp(x,y)));
            roads[rcount] = mp(x,y);
            existingRoads.insert(rcount);
            rcount++;
        }else{
            int x; cin>>x;
            x--;
            v.push_back(mp(c, mp(x,-1)));
            if(c=='R') existingRoads.erase(x);
            if(c=='D') activated[x]=false;
        }
    } 
    vector<int> ans(n,-1);
    vector<vector<int>> adj(n);
    for(auto e: existingRoads){
        adj[roads[e].first].push_back(roads[e].second);
        adj[roads[e].second].push_back(roads[e].first);
    }
    for(int i=0;i<activated.size();i++) if(activated[i] && ans[i]==-1) dfs(i, ans, adj,q);
    for(int i=q-1;i>=0;i--){
        char c=v[i].first; int x=v[i].second.first;
        if(c=='A')continue;
        if(c=='D') if(ans[x]==-1) dfs(x, ans, adj, i);
        if(c=='R'){
            int x1 = roads[x].first;
            int x2 = roads[x].second;
            adj[x1].push_back(x2);
            adj[x2].push_back(x1);
            if(ans[x1]!=-1) dfs(x1, ans, adj, i);
            if(ans[x2]!=-1) dfs(x2, ans, adj, i);
        }
    }
    for(auto e: ans)cout<<e<<"\n";
}