#include<bits/stdc++.h>
using namespace std;
using ll = long long;
vector<int> getPrimes(int x){
    vector<bool> isPrime(x+1, true);
    isPrime[1]=false;
    for(int i=2;i*i<=x;i++){
        if(isPrime[i]){
            for(int j=i*i; j<=x;j+=i) isPrime[j]=false;
        }
    }
    vector<int> ans;
    for(int i=0;i<=x;i++) if(isPrime[i]) ans.push_back(i);
    return ans;
}
ll power(int base, int exp){
    ll ret=1;
    while(exp--)ret*=(ll)base;
    return ret;
}
int main(){
    freopen("exercise.in","r",stdin);
    freopen("exercise.out","w",stdout);
    int n; ll mod; cin>>n>>mod;

    vector<int> primes=getPrimes(n+1);
    vector<vector<ll>> dp(primes.size(), vector<ll>(n+1,0));
    dp[0][0]=1;
    for(int i=0;i<primes.size()-1;i++){
        for(int j=0;j<=n;j++){
            dp[i+1][j]+=dp[i][j];
            dp[i+1][j]%=mod;
            int p=1;
            while((ll)j+power(primes[i+1], p)<=n){
                dp[i+1][j+power(primes[i+1],p)]+=dp[i][j]*power(primes[i+1],p);
                dp[i+1][j+power(primes[i+1],p)]%=mod;
                p++;
            }
        }
    }
    ll sum=0;
    for(int i=0;i<=n;i++){
        sum+=dp[primes.size()-1][i];
        sum%=mod;
    }
    cout<<sum<<'\n';
}