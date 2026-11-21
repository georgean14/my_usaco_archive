#include<bits/stdc++.h>
using namespace std;
vector<int> parent,sizes;
int find(int x) { return parent[x]==x?x:(parent[x]=find(parent[x])); }
bool merge(int a, int b){
    a=find(a); b=find(b);
    if (a==b) return false;
    if (sizes[a]<sizes[b]) { swap(a, b); }
    sizes[a]+=sizes[b];
    parent[b]=a;
    return true;
}
int main(){
    int n,m; cin>>n>>m;
    vector<vector<int>> adj(n);
    for(int i=0;i<m;i++){
        int a,b;cin>>a>>b;a--;b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq; // # of adj, index
    for(int i=0;i<n;i++) pq.push({adj[i].size(), i});
    vector<int> nAdj(n);
    for(int i=0;i<n;i++) nAdj[i]=adj[i].size();
    vector<pair<int,int>> eachTimeRemoved;

    vector<bool> finished(n,false);
    while(!pq.empty()){
        if(finished[pq.top().second] || pq.top().first<=0) {pq.pop(); continue;}
        vector<pair<int,int>> cur;
        int curAdj = pq.top().first;
        while(!pq.empty() && pq.top().first==curAdj) {
            if(!finished[pq.top().second]) cur.push_back(pq.top());
            pq.pop();
        }
        for(auto p : cur){
            int numAdj = p.first;
            int idx = p.second;
            eachTimeRemoved.push_back({idx, curAdj});
            for(auto e : adj[idx]){
                if(finished[e]) continue;
                pq.push({nAdj[e]-1, e});
                nAdj[e]--;
            }
            finished[idx]=true;
        }
    }
    reverse(eachTimeRemoved.begin(), eachTimeRemoved.end());
    for(int i=0;i<n;i++){parent.push_back(i); sizes.push_back(1);}

    int ans=1;
    int maxSize=1;
    vector<bool> vis(n,false);
    vis[eachTimeRemoved[0].first]=true;
    for(int i=1;i<eachTimeRemoved.size();i++){
        vis[eachTimeRemoved[i].first]=true;
        for(auto e: adj[eachTimeRemoved[i].first]){
            if(!vis[e]) continue;
            merge(e, eachTimeRemoved[i].first);
            maxSize=max(maxSize, sizes[find(e)]);
        }
        ans=max(ans, maxSize*eachTimeRemoved[i].second);
    }
    cout<<ans<<'\n';
}