#include<bits/stdc++.h>

using namespace std;

void dfs(int x, vector<int>& v, vector<vector<int>>& adj, map<int,vector<int>>& m, vector<int>& ans){
    for(auto adjbreed: adj[v[x]]){
        for(auto e: m[adjbreed]){
            if(ans[x]+(abs(x-e))<ans[e]){
                ans[e]=ans[x]+(abs(x-e));
                dfs(e, v, adj, m,ans);
            }
        }
    }
}

int main(){
    int n,k; cin>>n>>k;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    for(int i=0;i<n;i++)v[i]--;
    vector<vector<int>> adj(k);
    for(int i=0;i<k;i++){
        for(int j=0;j<k;j++){
            char c; cin>>c;
            if((c-'0')==1)adj[i].push_back(j);
        }
    }
    map<int,vector<int>> m;
    for(int i=0;i<n;i++)m[v[i]].push_back(i);
    vector<int> ans(n,1e8);
    ans[0]=0;
    dfs(0, v, adj, m,ans);
    if(ans.back()==1e8) cout<<-1<<'\n';
    else cout<<ans.back()<<'\n';
}