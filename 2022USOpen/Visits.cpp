#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b) 

vector<pair<int,ll>> adj;
vector<bool> visited;

int cycleStart=0;
ll minMoo = INT64_MAX;

void dfs(int i){
    visited[i]=true;
    int cur = i;
    while(true){
        cur = adj[cur].first;
        if(visited[cur]) break;
        visited[cur]=true;
    }
    int cycleStart=cur;
    cur = adj[cur].first;
    minMoo = min(minMoo, adj[cur].second);
    while(cycleStart!=cur){
        cur=adj[cur].first;
        minMoo = min(minMoo, adj[cur].second);
    }
}

void dfs2(int i){
    minMoo = min(minMoo, adj[i].second);
    if(adj[i].first == cycleStart) return;
    dfs2(adj[i].first);
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n; cin>>n;

    adj.resize(n, mp(-1,1));
    visited.resize(n,false);

    ll ans=0;

    for(int i=0;i<n;i++){
        int target;
        ll moo; cin>>target>>moo;
        adj[i] = mp(target-1, moo);
        ans+=(ll)moo;
    }
    int c=0;

    for(int i=0;i<n;i++){
        if(!visited[i]){
            minMoo=INT64_MAX;
            dfs(i);
            ans-=minMoo;
        }
    }
    cout<<ans;
}