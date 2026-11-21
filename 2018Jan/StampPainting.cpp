#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod=1e9+7;
ll powe(ll a, ll e) {
    if (e==0) return 1;
    ll ans = powe(a, e/2);
    ans *=ans;
    ans%=mod;
    if (e%2) { ans*=a; ans%=mod; }
    return ans;
}
int main(){
    freopen("spainting.in", "r", stdin);
    freopen("spainting.out", "w", stdout);
    int n,m,k; cin>>n>>m>>k;

    vector<ll> dp(n+1,0);
    dp[0]=0;
    ll curSum=0;
    for(int i=1;i<=n;i++){
        dp[i]=(curSum)*(m-1);
        dp[i]%=mod;
        if(i<k) {
            dp[i]+=m;
            dp[i]%=mod;
        }

        curSum+=dp[i];
        curSum%=mod;
        if(i-k+1>=0) curSum-=dp[i-k+1];
        curSum+=mod;
        curSum%=mod;
    }
    ll ans=(powe(m,n)+mod-dp[n])%mod;
    cout<<ans;
}