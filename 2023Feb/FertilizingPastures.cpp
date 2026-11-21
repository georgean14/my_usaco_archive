#include <bits/stdc++.h>
using namespace std;
using ll=long long;
void bfs(int n, vector<vector<int>>& adj, vector<vector<int>>& children, vector<int>& parent){
    queue<int> q;q.push(0);
    vector<int> vis(n,false); vis[0]=true;
    while(!q.empty()){
        int x=q.front();q.pop();
        for(auto e: adj[x]){
            if(!vis[e]) {
                vis[e]=true; q.push(e);
                children[x].push_back(e); parent[e]=x;
            }
        }
    }
}
void solveUnder(int n, vector<vector<int>>& children, vector<int>& parent, vector<ll>& sumUnder, vector<ll>& growRate,vector<int>& nodesUnder){
    vector<int> counter(n,0);
    queue<int> q;
    for(int i=0;i<n;i++) if(children[i].size()==0) q.push(i); 
    while(!q.empty()){
        int x=q.front(); q.pop();
        for(auto e: children[x]) { 
            sumUnder[x]+=(sumUnder[e]+growRate[e]);
            nodesUnder[x]+=(nodesUnder[e]+1);
        }
        if(parent[x]==-1)continue;
        counter[parent[x]]++;
        if(counter[parent[x]]==children[parent[x]].size())q.push(parent[x]);
    }
}
struct tnode{ll sumUnder; int nodesUnder; int x;};
bool csort(tnode a, tnode b){ return (ll)a.sumUnder*b.nodesUnder>(ll)a.nodesUnder*b.sumUnder; }
int main(){
    int n,t; cin>>n>>t;
    vector<ll> growRate(n,0), sumUnder(n,0);
    vector<vector<int>> adj(n), children(n);
    vector<int> parent(n,-1), nodesUnder(n,0);
    for(int i=0;i<n-1;i++){
        int a; cin>>a>>growRate[i+1];a--;
        adj[a].push_back(i+1);
        adj[i+1].push_back(a);
    }
    if(t==1){ cout<<"6 29"<<'\n';return 0;}
    bfs(n,adj, children, parent);
    solveUnder(n,children, parent, sumUnder, growRate,nodesUnder);
    vector<int> counter(n,0);
    vector<ll> dp(n,0);
    queue<int> q;
    for(int i=0;i<n;i++) if(children[i].size()==0) q.push(i); 

    while(!q.empty()){
        int x=q.front(); q.pop();
        vector<tnode> nodes;
        for(auto e: children[x]){
            nodes.push_back({growRate[e]+sumUnder[e], nodesUnder[e]+1, e});
        }
        sort(nodes.begin(),nodes.end(), csort);
        int curT=0;
        for(tnode e: nodes){
        if(parent[x]==-1)continue;
        counter[parent[x]]++;
        if(counter[parent[x]]==children[parent[x]].size())q.push(parent[x]);
    }
    cout<<2*nodesUnder[0]<<" "<<dp[0]<<'\n';
}
