#include <bits/stdc++.h>
using namespace std;
bool csort(pair<int,char> a, pair<int,char>b){ return a.second<b.second; }
void solve(){
    int n,m; cin>>n>>m;
    vector<vector<pair<int,char>>> adj(n);
    for(int i=0;i<m;i++){
        int a, b; char c; cin>>a>>b>>c;
        adj[a-1].push_back({b-1,c});
        adj[b-1].push_back({a-1,c});
    }
    for(int i=0;i<n;i++){
        sort(adj[i].begin(), adj[i].end(),csort);
        while(!adj[i].empty() && adj[i].back().second>adj[i][0].second) adj[i].pop_back();
    }
    if(m==0){cout<<0<<'\n'; return; }
    vector<int> ans(n,-1); ans[0]=0;
    queue<int> q;q.push(0);
    char bestLetter=adj[0][0].second;
    while(!q.empty()){
        vector<pair<int,char>> v;
        char t='{';
        int x;
        while(!q.empty()){
            x=ans[q.front()];
            v.push_back({q.front(), adj[q.front()][0].second});
            t=min(t, adj[q.front()][0].second);
            q.pop();
        }
        if(t<=bestLetter){
            for(auto e: v){
                if(e.second!=t)continue;
                for(auto nxt: adj[e.first]){
                    if(ans[nxt.first]==-1){
                        ans[nxt.first]=x+1;
                        q.push(nxt.first);
                    }
                }
            }
            bestLetter=t;
        }
    }
    for(int i=0;i<ans.size();i++){
        if(i==ans.size()-1) cout<<ans[i]<<'\n';
        else cout<<ans[i]<<" ";
    }
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}