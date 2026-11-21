#include<bits/stdc++.h>
using namespace std;
using ll = long long;
void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

int main(){
    setIO("atlarge");
    int n,k; cin>>n>>k; k--;
    vector<vector<int>> adj(n);
    for(int i=0;i<n-1;i++){
        int a,b; cin>>a>>b;
        a--;b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    if(adj[k].size()==1){ cout<<1<<'\n';return 0; }

    vector<int> dist(n,-1); dist[k]=0;
    queue<int> _q; _q.push(k);
    vector<int> parent(n,-1); parent[k]=k;
    vector<vector<int>> children(n);
    while(!_q.empty()){
        int x=_q.front(); _q.pop();
        for(auto e: adj[x]){
            if(dist[e]==-1){
                dist[e]=dist[x]+1;
                _q.push(e);
                parent[e]=x;
                children[x].push_back(e);
            }
        }
    }
    queue<int> q;
    vector<int> dp(n,-1), minDist(n,1e8);
    for(int i=0;i<children.size();i++){
        if(children[i].size()==0){
            q.push(i);
            dp[i]=1;
            minDist[i]=dist[i];
        }
    }
    vector<int> pcount(n, 0);
    while(!q.empty()){
        int x=q.front(); q.pop();
        int a=0;
        for(auto e: children[x]){
            minDist[x]=min(minDist[x], minDist[e]);
            a+=dp[e];
        }
        if((minDist[x]-dist[x])<=dist[x]) dp[x]=1;
        else{
            dp[x]=a;
        }
        pcount[parent[x]]++;
        if(pcount[parent[x]]==children[parent[x]].size()) q.push(parent[x]);
    }
    cout<<dp[k]<<'\n';
    // for(auto e: dp)cout <<e<<" ";
}