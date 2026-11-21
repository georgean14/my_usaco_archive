#include<bits/stdc++.h>
using namespace std;
vector<int> parent;
int find(int x) { return parent[x]==x?x:(parent[x]=find(parent[x])); }

int mergeAdj(int a, int b, vector<vector<int>>& adj){
    a=find(a); b=find(b);
    if (a == b) return a;
    if(adj[b].size()>adj[a].size()) swap(a,b); 
    for(auto e: adj[b]) adj[a].push_back(find(e));
    adj[b].clear();
    parent[b]=a;
    return a;
}
int main(){
    freopen("fcolor.in", "r", stdin);
    freopen("fcolor.out", "w", stdout);
    int n,m; cin>>n>>m;
    vector<vector<int>> likes(n); // if a likes b, likes[b]={a}
    for(int i=0;i<m;i++){
        int a,b; cin>>a>>b;
        a--; b--;
        likes[a].push_back(b);
    }
    for(int i=0;i<n;i++) parent.push_back(i);
    queue<int> q;
    for(int i=0;i<n;i++) if(likes[i].size()>=2) q.push(i);
    while(!q.empty()){
        int x = q.front();
        if (likes[x].size() <= 1) { 
            q.pop(); 
            continue; 
        }
        int a = likes[x].back(); 
        likes[x].pop_back();
        if (find(a) == find(likes[x].back())) continue;
        
        int merged = mergeAdj(a, likes[x].back(), likes);
        if(likes[merged].size() >= 2) q.push(merged);
    }
    for(int i=0;i<parent.size();i++){
        parent[i]=find(parent[i]);
    }
    map<int,int> mm;
    vector<int> ans(n);
    ans[0]=1;
    mm[parent[0]]=1;
    int nxt=2;
    for(int i=1;i<n;i++){
        if(mm.find(parent[i])!=mm.end()){
            ans[i]=mm[parent[i]];
        }else{
            ans[i]=nxt;
            mm.insert({parent[i],nxt});
            nxt++;
        }
    }

    for(auto e: ans)cout<<e<<'\n';

}