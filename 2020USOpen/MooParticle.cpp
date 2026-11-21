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

int n;
vector<pair<ll,ll>> a;
vector<int> comp;
vector<bool> visited;
set<int> unvisited;

bool customsort(pair<ll,ll> p1, pair<ll,ll> p2){
    if(p1.first==p2.first) return p1.second<p2.second;
    return p1.first<p2.first;
}

void dfs(int i){
    if(visited[i]) return;
    // printf("doign %d\n",i);
    visited[i]=true;
    unvisited.erase(i);
    vector<int> to_visit;
    for(auto e: unvisited){
        // printf("e=%d: (%lld, %lld), i=%d: (%lld, %lld)\n",e,a[e].first,a[e].second, i, a[i].first, a[i].second);
        if((a[e].first<=a[i].first && a[e].second<=a[i].second)||(a[e].first>=a[i].first && a[e].second>=a[i].second)) {
            // cout<<"in\n";
            to_visit.push_back(e);
        }
    }
    for(auto e: to_visit) dfs(e);
}

int main(){
    setIO("moop");
    cin>>n;
    comp.resize(n,-1);
    visited.resize(n, false);
    for(int i=0;i<n;i++){
        ll x,y; cin>>x>>y;
        a.push_back(mp(x,y));
        unvisited.insert(i);
    }
    // for(int i=0;i<n;i++){
    //     cout<<"i="<<i<<": ";
    //     printf("(%lld, %lld)\n", a[i].first, a[i].second);
    // }
    int ans=0;
    for(int i=0;i<n;i++){
        if(!visited[i]) {
            ans++;
            dfs(i);
        }
    }

    cout<<ans;
    

}