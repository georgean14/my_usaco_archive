#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll divide(ll a, ll b) {return (a+b-1)/b;}
int main(){
    int n; cin>>n;
    vector<ll> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    set<int> idxs;
    for(int i=1;i<n;i++) if(v[i]>v[i-1]) idxs.insert(i);
    int q; cin>>q;
    while(q--){
        int i; ll x,t;
        cin>>i>>x>>t; i--;
        if(i-1>0) if(v[i]>v[i-1])idxs.erase(i);
        if(i+1<n) if(v[i+1]>v[i])idxs.erase(i+1);
        v[i]=x;
        if(i-1>0) if(v[i]>v[i-1])idxs.insert(i);
        if(i+1<n) if(v[i+1]>v[i])idxs.insert(i+1);
        ll cyc=v[0]+1;
        for(auto e: idxs){
            if(cyc>((ll)1e18/divide(v[e], v[e-1]))){cyc=-1; break;}
            cyc*=(divide(v[e], v[e-1]));
        }
        if(cyc==-1){ cout<<0<<'\n'; continue; }
        t-=(n-1);
        ll ans=(t/cyc)*v.back();
        cout<<ans<<'\n';
    }
}