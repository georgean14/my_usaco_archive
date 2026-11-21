#include<bits/stdc++.h>
using namespace std;
using ll = long long;
bool checkn(ll x, int n, vector<ll>& v){
    vector<ll> t;
    ll c=0, d=x;
    while(t.size()<x){ c+=d; t.push_back(c); d--; }
    int helper = 1;
    int ti=0;
    for(int vi=0;vi<v.size();vi++) {
        while(ti<t.size() && v[vi]>=t[ti]) ti++;
        if((vi+1-ti)==helper && (vi!=v.size()-1)) helper++;
    }
    if(helper >= n-x+1) return true;
    return false;
}
void solve(){
    int n; cin>>n;
    vector<ll> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    sort(v.begin(),v.end());
    ll ans = v.back();
    ll l=1, r=n;
    while(l<=r){
        ll b=l+(r-l)/2;
        if(checkn(b,n,v)){ans=min(ans, (b*(b+1))/2); r=b-1;}
        else l=b+1;
    }
    cout<<ans<<'\n';
}

int main(){
    int t; cin>>t;
    while(t--)solve();
}