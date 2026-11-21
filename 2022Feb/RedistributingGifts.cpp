#include<bits/stdc++.h>

using namespace std;

int bfs(int start, vector<vector<int>>& adj, int n){
    queue<pair<int,int>> q; q.push({start, -1});
    while(!q.empty()){
        pair<int,int> t=q.front();q.pop();
        for(auto e: adj[t.first]){
            
        }
    }
}

int main(){
    int n; cin>>n;
    vector<vector<int>> v(n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int x; cin>>x; x--;
            v[i].push_back(x);
        }
    }
    vector<vector<int>> adj(n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(i==v[i][j]) break;
            adj[i].push_back(v[i][j]);
        }
    }

    for(int i=0;i<n;i++){
        cout<<bfs(i, adj, n)<<'\n';
    }
}