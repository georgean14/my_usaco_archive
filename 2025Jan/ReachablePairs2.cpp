#include<bits/stdc++.h>
using namespace std;
using ll = long long;
class DSU {
public:
    vector<int> parents,sizes,activated;
public:
    DSU(int size) : parents(size), sizes(size, 1), activated(size, 0){ for(int i=0;i<size;i++) { parents[i]=i; } } 
    int find(int x) { return parents[x]==x?x: (parents[x]=find(parents[x])); }
    bool unite(int x, int y) {
        int xx=find(x), yy=find(y);
        if(xx==yy){ return false; }
        if(sizes[xx]<sizes[yy]) { swap(xx, yy); }
        sizes[xx]+=sizes[yy];
        activated[xx]+=activated[yy];
        parents[yy]=xx;
        return true;
    }
    bool connected(int x, int y) { return find(x)==find(y); }
    int getsz(int x) { return sizes[find(x)]; }
    int getactivated(int x) { return activated[find(x)]; }
    void activate(int x) { activated[find(x)]++; }
};

ll choose2(int n){return ((ll)n*((ll)n-1))/2;}

int main(){
    int n,m; string s; cin>>n>>m>>s;
    vector<vector<int>> adj(n);
    for(int i=0;i<m;i++){
        int a,b; cin>>a>>b;
        adj[a-1].push_back(b-1);
        adj[b-1].push_back(a-1);
    }
    DSU dsu(n);
    for(int i=0;i<n;i++){
        if(s[i]=='0')continue;
        for(auto e: adj[i]) { if(s[e]=='1') dsu.unite(i,e); }
    }
    ll ans=0;
    vector<ll> fans;
    for(int i=n-1;i>=0;i--){
        ans-=choose2(dsu.getactivated(i));
        dsu.activate(i);
        ans+=choose2(dsu.getactivated(i));
        for(auto e: adj[i]){
            if(e<i && s[e]=='0')continue;
            if(!dsu.connected(i, e)){
                ans-=(choose2(dsu.getactivated(e))+choose2(dsu.getactivated(i)));
                dsu.unite(e,i);
                ans+=(choose2(dsu.getactivated(e)));
            }
        }
        fans.push_back(ans);
    }
    reverse(fans.begin(),fans.end());
    for(int i=0;i<fans.size();i++)cout<<fans[i]<<'\n';
}