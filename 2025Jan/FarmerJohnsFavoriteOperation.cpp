#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void solve(){
    int n; ll m; cin>>n>>m;
    vector<ll> v;
    for(int i=0;i<n;i++){
        ll x; cin>>x;
        x=x%m;
        ll y = m-x;

        if(llabs(x)<llabs(y)) v.push_back(x);
        else v.push_back(y);
    }
    map<ll,int> count;
    for(int i=0;i<n;i++) count[v[i]]++;
    for(auto e :v) cout<<e<<" ";

    vector<pair<int,ll>> count_to_val;
    for(auto e: count) count_to_val.push_back(mp(e.second, e.first));
    sort(count_to_val.begin(), count_to_val.end(), greater<pair<int,int>>());   
    

}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    for(int i=0;i<t;i++) solve();
}