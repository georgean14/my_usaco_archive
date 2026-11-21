#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

#define debug(x) cout << #x << " = " << x << "\n";
#define vdebug(a) cout << #a << " = "; for(auto x: a) cout << x << " "; cout << "\n";

void solve(){
    int n,m,t;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<vector<pair<int,int>>> adj(n);
    for(int i=0;i<m;i++){
        int x,y,z; cin>>x>>y>>z;
        adj[x-1].push_back(mp(y-1, z));
        adj[y-1].push_back(mp(x-1, z));
    }
    
}

int main(){
    // ios_base::sync_with_stdio(false);
    // cin.tie(0);
    int t; cin>>t;
    while(t--)solve();
}