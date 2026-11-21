#include<bits/stdc++.h>
using namespace std;
bool solve(int x, int n, int rootnode,vector<vector<int>>& children,vector<int>& v){
    for(int i=0;i<n;i++){
        vector<int> mods(x,0);
        for(auto e:children[i]) mods[(v[e]+1)%x]++;
        int extra=0;
        for(int t=1;t<=x/2;t++){
            if((x%2==0)&&(t==(x/2))) {
                mods[t]%=2;
                if(mods[t]==1) {if(extra!=0) return false; extra=t;}
                continue;
            }
            int samt=min(mods[t],mods[x-t]);
            mods[t]-=samt; mods[x-t]-=samt;
            if(mods[t]>1 || (mods[x-t]>1))return false;
            if(mods[t]==1) { if(extra!=0)return false; extra=t; }
            if(mods[x-t]==1) { if(extra!=0)return false; extra=x-t; }
        }
        if((i==rootnode)&&(extra!=0)) return false;
    }
    return true;
}
int main(){
    freopen("deleg.in","r",stdin);
    freopen("deleg.out","w",stdout);
    int n; cin>>n;
    vector<vector<int>> adj(n),children(n);
    int over2=0;
    for(int i=0;i<n-1;i++){
        int a,b; cin>>a>>b; a--;b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int rootnode, maxDeg=0;
    for(int i=0;i<n;i++){
        if(adj[i].size()>maxDeg){
            maxDeg=adj[i].size();
            rootnode=i;
        }
    }
    vector<int>leaves, parent(n, rootnode),v(n,0),counter(n,0);
    queue<int> q;q.push(rootnode);
    while(!q.empty()){
        int x=q.front(); q.pop();
        for(auto e: adj[x]){
            if(e==parent[x])continue;
            parent[e]=x;
            q.push(e);
            children[x].push_back(e);
        }
        if(children[x].size()==0)leaves.push_back(x);
    }
    for(auto e: leaves)q.push(e);
    while(!q.empty()){
        int cur=q.front(); q.pop();
        for(auto e: children[cur]) v[cur]+=(v[e]+1);
        counter[parent[cur]]++;
        if(counter[parent[cur]]==children[parent[cur]].size())q.push(parent[cur]);
    }
    for(int x=1;x<n;x++){
        if((n-1)%x==0){
            if(solve(x,n,rootnode,children,v))cout<<1;
            else cout<<0;
        }
        else cout<<0;
    }
}
/*
    for(int i=0;i<n;i++) if(adj[i].size()>2)over2++;
    if(over2==1){
        vector<int> v;
        for(auto e: leaves)v.push_back(dist[e]);
        for(int x=1;x<n;x++){
            if((n-1)%x==0){
                vector<int> mods(x,0);
                for(auto e: v) mods[e%x]++;
                bool works=1;
                for(int t=1;t<=x/2;t++){
                    if((x%2==0)&&(t==(x/2))) {
                        mods[t]%=2;
                        if(mods[t]==1) {works=0; break;}
                        continue;
                    }
                    int samt=min(mods[t],mods[x-t]);
                    mods[t]-=samt; mods[x-t]-=samt;
                    if(mods[t]>0) { works=0; break;}
                    if(mods[x-t]>0) { works=0; break; }
                }
                cout<<works;
            }
            else cout<<0;
        }
        return 0;
    }
*/