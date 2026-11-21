#include <bits/stdc++.h>
using namespace std;
class dsu {
public:
    vector<int> parents,sizes,cow;
    dsu(int size) : parents(size), cow(size,-1), sizes(size, 1){ for(int i=0;i<size;i++) { parents[i]=i; } } 
    int find(int x) { return parents[x]==x?x: (parents[x]=find(parents[x])); }
    bool merge(int x, int y) {
        int xx=find(x), yy=find(y);
        if(xx==yy){ return false; }
        if(sizes[xx]<sizes[yy]) { swap(xx, yy); }
        sizes[xx]+=sizes[yy];
        parents[yy]=xx;
        cow[xx]=max(cow[xx],cow[yy]);
        return true;
    }
    bool connected(int x, int y) { return find(x)==find(y); }
    int getsz(int x) { return sizes[find(x)]; }
    int getcow(int x) { return cow[find(x)]; }
    void changecow(int x, int c) { cow[find(x)]=c; }
};
int main(){
    int n,q; cin>>n;
    vector<int> v(n), to(n);
    for(int i=0;i<n;i++) { cin>>v[i]; to[i]=--v[i]; }
    vector<vector<int>> at(n);
    vector<pair<int,int>> queries;
    cin>>q;
    for(int i=0;i<q;i++){
        int x;char c; cin>>x>>c; x--;
        int cow=(c=='C'?0:(c=='O'?1:2));
        at[x].push_back(cow); to[x]=x;
        queries.push_back({x,cow});
    }
    std::reverse(queries.begin(),queries.end());
    vector<vector<int>> traceans;
    dsu dsu(n);
    for(int i=0;i<n;i++) { dsu.merge(i, to[i]); }
    for(int i=0;i<n;i++) if(!at[i].empty())dsu.changecow(i, at[i].back());
    for(int idx=0;idx<q;idx++){
        vector<int> tans(3,0);
        int ssz = dsu.getsz(queries[idx].first);
        tans[at[queries[idx].first].back()]-=ssz;
        at[queries[idx].first].pop_back();
        if(!at[queries[idx].first].empty()) {
            tans[at[queries[idx].first].back()]+=ssz;
            dsu.changecow(queries[idx].first, at[queries[idx].first].back());
        }
        else{
            dsu.changecow(queries[idx].first, -1);
            bool con = dsu.connected(queries[idx].first, v[queries[idx].first]);
            dsu.merge(queries[idx].first, v[queries[idx].first]);
            if(!con&&dsu.getcow(queries[idx].first)!=-1) tans[dsu.getcow(queries[idx].first)]+=ssz;
        }
        traceans.push_back(tans);
    }
    std::reverse(traceans.begin(),traceans.end());
    int aa=0,bb=0, cc=0;
    for(vector<int> e: traceans){
        aa-=e[0]; bb-=e[1]; cc-=e[2];
        cout<<aa<<" "<<bb<<" "<<cc<<'\n';
    }
}