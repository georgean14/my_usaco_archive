#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int n, w; 
vector<pair<int,int>> v;
bool check(ll ratio){
    vector<ll> dp(w+1, -1e18);
    dp[0]=0;
    for(int i=0;i<n;i++){
        ll val = 1000*v[i].second-ratio*v[i].first;
        for(int j=w;j>=0;j--) if(dp[j]!=-1e18) dp[min(w,v[i].first+j)]=max(dp[min(w,v[i].first+j)], dp[j]+val);
    }
    return dp[w]>=0;
}
int main(){	
    freopen("talent.in", "r", stdin);
	freopen("talent.out", "w", stdout);
    cin>>n>>w;
    v.resize(n);
    for(int i=0;i<n;i++) cin>>v[i].first>>v[i].second;
    ll l=1,r=1e9+1;
    ll ans;
    while(l<=r){
        ll ratio=l+(r-l)/2;
        if(check(ratio)){ ans=ratio; l=ratio+1; }
        else r=ratio-1;
    }
    cout<<ans<<'\n';
}