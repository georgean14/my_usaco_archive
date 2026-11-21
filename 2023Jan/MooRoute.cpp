#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll mod = 1e9+7;
const int MAXN = 1e6+5;
ll factorial[MAXN];
ll inv[MAXN];
ll mul(ll a, ll b) { return (a*b)%mod; }
void computeFactorials() { factorial[0]=1; for (int i=1;i<MAXN;i++) factorial[i]=mul(factorial[i-1],i); }
ll exp(ll a, ll e) {
    if (e==0) return 1;
    ll ans=exp(a, e/2); ans = mul(ans, ans);
    if (e%2) ans=mul(ans, a);
    return ans;
}
ll binv(ll a) { return exp(a,mod-2); }
void computeInv(){ inv[MAXN-1]=binv(factorial[MAXN-1]); for (int i=MAXN-2;i>=0;i--) inv[i]=mul(inv[i+1],i+1); }
ll choose(ll n, ll k) { if(n<k)return 0; return mul(factorial[n], mul(inv[k],inv[n-k])); }
int main(){
    computeFactorials();
    computeInv();
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    ll ans=1;
    for(int i=1;i<n;i++){
        if(v[i]<v[i-1]) ans=(ans*choose(v[i-1]/2, v[i]/2))%mod;
        else if(v[i]>v[i-1]) {
            if((v[i-1]%2==0) && (v[i]%2==0)) ans=(ans*choose(v[i]/2-1, v[i-1]/2-1))%mod;
            else ans=(ans*choose((v[i]/2)-1, v[i-1]/2))%mod;
        }
    }
    cout<<ans<<'\n';
}