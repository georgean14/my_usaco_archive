#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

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
    setIO("mootube");
    int n,q; cin>>n>>q;
    vector<pair<int,pair<int,int>>> v, queries;
    for(int i=0;i<n-1;i++){
        int x,y,z; cin>>x>>y>>z; x--; y--;
        v.push_back(mp(z, mp(x,y)));
    }
    sort(v.begin(),v.end(),[](pair<int,pair<int,int>> a, pair<int,pair<int,int>> b){return a.first>b.first;});
    for(int i=0;i<q;i++){
        int x,y; cin>>x>>y; y--;
        queries.push_back(mp(i, mp(x,y)));
    }
    sort(queries.begin(),queries.end(), [](pair<int,pair<int,int>> a, pair<int,pair<int,int>> b){return a.second.first>b.second.first;});
    vector<int> ans(q);

    for(int i=0;i<n;i++)parent.push_back(i);
    sizes.resize(n, 1);
    int vi=0;
    for(int i=0;i<q;i++){
        int idx = queries[i].first, k = queries[i].second.first, vid = queries[i].second.second;
        while(v[vi].first>=k && vi<n){ merge(v[vi].second.first, v[vi].second.second); vi++; }
        ans[idx]=sizes[find(vid)];
    }
    for(auto e: ans)cout<<e-1<<'\n';
}