#include<bits/stdc++.h>
using namespace std;
using ll = long long;

const ll MOD = 1e9+7;
const int MAXN = 1e6+1;

ll factorial[MAXN];
 
ll mul(ll a, ll b) { return (a*b); }
 
void computeFactorials() {
    factorial[0] = 1;
    for (int i=1;i<=MAXN;i++) factorial[i]=mul(factorial[i-1],i);
}
 
ll exp(ll a, ll e) {
    if (e==0) return 1;
    ll ans=exp(a, e/2);
    ans = mul(ans, ans);
    if (e%2) ans=mul(ans, a);
    return ans;
}

ll binv(ll a) { return exp(a, MOD - 2); }
 
ll choose(ll n, ll k) {
    int ans = factorial[n];
    ans = mul(ans, binv(factorial[k]));
    ans = mul(ans, binv(factorial[n-k]));
    return ans;
}



int main(){
    int t,k; cin>>t>>k;
    t--;
    computeFactorials();
    if(t%2==1){
        if(k>30){
            cout<<compute(t)<<'\n';
        }else{
            double mu = (double)1/exp(2,k);
            double hi = compute(t);
            double mid = t/2;
            double lo = (mid-(hi-mid));
            cout<<"hi = "<<hi<<", mid = "<<mid<<", lo = "<<lo<<'\n';
            cout<<1+(1-mu)*(hi)+(mu)*(lo)<<'\n';
        }
    }
    if(t%2==0){
        ll denom1 = 0, denom2=0;
        ll num1 = 0, num2=0;
        for(int i=t/2;i<=t;i++){
            num1+=((i*choose(t, i)));
            denom1+=choose(t,i);
        }
        for(int i=0;i<t/2;i++){
            num2+=((i*choose(t, i)));
            denom2+=choose(t,i);
        }
        double a1 = (double)num1/denom1, answer=0.0, a2 = (double)num2/denom2;

        for(int i=1;i<=min(20, k);i++){
            answer+=(a1*exp((exp(2,t-1)-1), i-1)*(exp(2,t-1)+1))/(exp(exp(2,t),i));
            if(i==k) answer+=(a2/exp(exp(2,t),i));
        }
        cout<<answer+1.0<<'\n';
    }
}