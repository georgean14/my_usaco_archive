#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod = 1e9+7;
ll mul(ll a, ll b){ return (a%mod*b%mod)%mod; }
ll exponent(ll a, ll b){
    if(b==0) return 1;
    ll ans=exponent(a, b/2);
    ans=mul(ans,ans);
    if(b%2==1) ans=mul(ans, a);
    return ans;
}
int main(){
    freopen("poetry.in", "r", stdin);
    freopen("poetry.out", "w", stdout);
    int n,m,k; cin>>n>>m>>k;
    vector<pair<int,int>> v(n);
    for(int i=0;i<n;i++) cin>>v[i].first>>v[i].second;
    map<char,int> rhymeCount;
    for(int i=0;i<m;i++) {char cc; cin>>cc; rhymeCount[cc]++;}
    vector<ll> dp(k+1,  0),rhyme(n+1,0);
    dp[0]=1;
    for(int i=0;i<dp.size();i++){
        for(int j=0;j<n;j++){
            if(i-v[j].first>=0) { dp[i]+=dp[i-v[j].first]; dp[i]%=mod; } 
        }
    }
    for(int i=0;i<n;i++) { rhyme[v[i].second] += dp[k-v[i].first]; rhyme[v[i].second]%=mod; }
    ll ans=1;
    for(auto [trash, x]: rhymeCount){
        ll t=0;
        for(int i=0;i<rhyme.size();i++){
            if(rhyme[i]==0)continue;
            t+=exponent(rhyme[i], x);
            t%=mod;
        }
        ans=mul(ans, t);
    }
    cout<<ans<<'\n';
}