#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod = 1e9+7;
ll mul(ll a, ll b) { return (a*b)%mod; }
ll exp(ll a, ll e) {
    if(e==0) return 1;
    ll ans=exp(a,e/2);
    ans=mul(ans,ans);
    if (e%2) ans=mul(ans,a);
    return ans;
}
int main(){
    int n,l=0; ll d,val=0; cin>>n>>d;
    vector<pair<ll,bool>> v(n);
    for(int i=0;i<n;i++)cin>>v[i].first>>v[i].second;
    vector<int> psum(n+1,0);
    for(int i=0;i<n;i++) psum[i+1]=psum[i]+!v[i].second;
    vector<pair<ll,ll>> dp;
    for(int i=0;i<n;i++){
        if(i>0 && !v[i-1].second) val=(val*2)%mod;
        if(i>0 && v[i-1].second) val=(val+dp[i-1].first)%mod;
        while(v[l].first<(v[i].first-d)){ if(v[l].second) val = (val-((exp(2, psum[i]-psum[l])*dp[l].first)%mod)+mod)%mod; l++; }
        if(v[i].second)dp.push_back(dp.empty()?pair<ll,ll>{1,0}:pair<ll,ll>{(dp.back().first+dp.back().second+1)%mod, (dp.back().first+dp.back().second)%mod});
        else dp.push_back({0,(dp.empty()?0:(dp.back().first+dp.back().second)%mod+val)%mod});
    }
    cout<<(dp.back().first+dp.back().second)%mod;
}