#include<bits/stdc++.h>
using namespace std;
using ll = long long;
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
ll choose2(ll x){return ((x)*(x-1))/2;}
int main(){
    int n,m; string s;
    cin>>n>>m>>s;
    vector<unordered_set<int>>adj(n);
    for(int i=0;i<m;i++){
        int a,b; cin>>a>>b;
        a--;b--;
        if(a>b)swap(a,b);
        adj[a].insert(b);
    }
    for(int i=0;i<n;i++){
        if((s[i]=='1')&&(adj[i].size()>=2)){
            auto it1=adj[i].begin();
            while(it1!=adj[i].end()){
                // auto it2=it1; ++it2;
                auto it2=adj[i].begin(); 
                while(it2!=adj[i].end()){
                    int a=*it1, b=*it2;
                    if(a<b)adj[a].insert(b);
                    ++it2;
                }
                ++it1;
            }
        }
    }
    for(int i=0;i<n;i++) { 
        parent.push_back(i);
        sizes.push_back(1);
    }
    vector<ll> finalans;
    ll ans=0;
    for(int i=n-1;i>=0;i--){
        for(auto e: adj[i]){ // element i is adjacent to element e
            int a=find(e),b=find(i);
            if(a==b)continue;
            ans-=(choose2(sizes[a])+choose2(sizes[b]));
            merge(e,i);
            ans+=choose2(sizes[find(a)]);
        }
        finalans.push_back(ans);
    }
    for(int i=finalans.size()-1;i>=0;i--) cout<<finalans[i]<<'\n';
}