#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll mod = 1e9+7,MAXN = 1e6+5;
ll factorial[MAXN],inv[MAXN];
ll mul(ll a, ll b) { return (a*b)%mod; }
void computeFactorials() { factorial[0]=1; for(int i=1;i<MAXN;i++) factorial[i]=mul(factorial[i-1],i); }
ll exp(ll a, ll e) {
    if(e==0) return 1;
    ll ans=exp(a,e/2); ans=mul(ans,ans);
    if (e%2) ans=mul(ans,a); return ans;
}
ll binv(ll a) { return exp(a,mod-2); }
void computeInv(){ inv[MAXN-1]=binv(factorial[MAXN-1]); for(int i=MAXN-2;i>=0;i--) inv[i]=mul(inv[i+1],i+1); }
ll choose(ll n, ll k) { if(n<k) return 0; return mul(factorial[n], mul(inv[k],inv[n-k])); }
int main(){
    string s; ll k,n,l,numos=0, ans=1; cin>>k>>n>>l>>s;
    computeFactorials(); computeInv();
    for(int i=n-1;i>=0;i--){
        if(s[i]=='O')numos++;
        else{ans=(ans*choose(numos, k))%mod; numos-=k;}
    }
    cout<<exp(ans, l)<<'\n';
}