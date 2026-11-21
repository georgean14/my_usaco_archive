#include<bits/stdc++.h>

using namespace std;

void solve(){
    int n,m; cin>>n>>m;
    vector<int> c(n),s(n),f(n);
    for(int i=0;i<n;i++){ cin>>c[i];c[i]--; }
    for(int i=0;i<n;i++){ cin>>s[i];s[i]--; }
    for(int i=0;i<n;i++){ cin>>f[i];f[i]--; }
    vector<vector<int>> adj(n);
    for(int i=0;i<m;i++){
        int a,b; cin>>a>>b; a--;b--;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    vector<vector<int>> seen(n);
    seen[s[0]]={-1};

    queue<int> q; q.push(0);

    vector<bool> vis(n,false);
    vis[0]=true;

    while(!q.empty()){
        int x=q.front(); q.pop();
        for(auto e: adj[x]){
            if(!vis[e]){
                if(seen[c[e]].size()>0 && (seen[c[e]][0]==-1)){
                    vis[e]=true;
                    q.push(e);

                    if(seen[s[e]].size()>0 && (seen[s[e]][0]!=-1)){
                        for(auto ee:seen[s[e]]) {
                            vis[ee]=true;
                            q.push(ee);
                        }
                    }
                    seen[s[e]].push_back(0);
                    seen[s[e]][0]=-1;
                }else{
                    seen[c[e]].push_back(e);
                }
            } 
        }
    }

    for(int i=0;i<n;i++){
        if(!vis[i]&&(s[i]!=f[i])){
            cout<<"NO\n";
            return;
        }
    }

    cout<<"YES\n";
    // for(int i=0;i<n;i++){
    //     cout<<"visisted "<<i<<": ";cout<<vis[i]<<'\n';
    // }
}

int main(){
    int t;cin>>t;
    while(t--)solve();
}