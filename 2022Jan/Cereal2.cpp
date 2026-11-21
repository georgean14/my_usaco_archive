#include<bits/stdc++.h>

using namespace std;

struct edge{
    int cow;
    int to;
    bool first; 
};

vector<vector<edge>> adj;
vector<bool> visited1;
vector<bool> visited;
vector<bool> getsCereal;
vector<int> ans;

int startI=-1;
int edgeSkipped=-1;

void dfs1(int i, int parent=-1){
    visited1[i]=true;
    for(edge e : adj[i]){
        if(!visited1[e.to]) dfs1(e.to, i);
        else{
            if(e.to!=parent && startI==-1){
                if(e.first) startI=i;
                else startI = e.to;
                edgeSkipped = e.cow;
            }
        }
    }
}

void dfs(int i){
    visited[i]=true;
    for(edge e: adj[i]){
        if(!visited[e.to] && e.cow!=edgeSkipped){
            ans.push_back(e.cow);
            getsCereal[e.cow]=true;
            dfs(e.to);
        }
    }
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n,m;
    cin>>n>>m;

    adj.resize(m);
    visited1.resize(m,false);
    visited.resize(m,false);
    getsCereal.resize(n, false);

    for(int i=0;i<n;i++){
        int a,b; cin>>a>>b;
        adj[a-1].push_back({i, b-1, true});
        adj[b-1].push_back({i, a-1, false});
    }

    for(int i=0;i<m;i++){
        startI=-1;
        edgeSkipped = -1;
        if(visited1[i]) continue;
        dfs1(i);
        if(startI==-1){
            dfs(i);
        }else{
            ans.push_back(edgeSkipped);
            getsCereal[edgeSkipped]=true;
            dfs(startI);
        }
    }

    int hungry_cows=0;
    for(int i=0;i<n;i++){
        if(!getsCereal[i]){
            hungry_cows++;
            ans.push_back(i);
        }
    }
    cout<<hungry_cows<<'\n';
    for(auto e: ans) cout<<e+1<<"\n";

}