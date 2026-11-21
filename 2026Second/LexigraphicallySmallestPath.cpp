#include<bits/stdc++.h>
using namespace std;
using ll = long long;
bool comp(pair<int,char> p1, pair<int,char>p2){
    return p1.second<p2.second;
}
void solve(){
    int n,m; cin>>n>>m;
    vector<vector<pair<int,char>>> adj(n);
    for(int i=0;i<m;i++){
        int a,b; char c; cin>>a>>b>>c;
        a--;b--;
        adj[a].push_back({b,c});
        adj[b].push_back({a,c});
    }
    for(int i=0;i<n;i++){
        sort(adj[i].begin(), adj[i].end(), comp);
        while(!adj[i].empty() && (adj[i].back().second!=adj[i][0].second)) adj[i].pop_back();
    }
    vector<int> ans(n,-1); ans[0]=0;
    vector<int> q;q.push_back(0);
    int cnt=1;
    while(!q.empty()){
        vector<pair<int,char>> t;
        for(int i=0;i<q.size();i++) for(auto e: adj[q[i]]) if(ans[e.first]==-1) t.push_back(e);
        sort(t.begin(),t.end(),comp);
        while(!t.empty() && (t.back().second!=t[0].second)) t.pop_back();
        q.clear();
        for(int i=0;i<t.size();i++){
            q.push_back(t[i].first);
            ans[t[i].first]=cnt;
        }
        cnt++;
    }
    for(int i=0;i<ans.size();i++){
        if(i==ans.size()-1)cout<<ans[i]<<'\n';
        else cout<<ans[i]<<" ";
    }
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}