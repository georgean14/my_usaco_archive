#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod=1e9+7;
int solve(int n){
    vector<ll> dp(n+1,0);
    dp[0]=1ll; dp[1]=1ll;dp[2]=2ll;
    for(int i=3;i<=n;i++){
        dp[i]=(dp[i-1]+dp[i-2])%mod;
        dp[i]=(dp[i]+dp[i-2])%mod;
        dp[i]=(dp[i]-dp[i-3])%mod;
        dp[i]=(dp[i]+mod)%mod;
    }
    return dp[n];
}
ll solvecsum(int i, int startLen, int endLen, vector<ll>& cum){
    if(startLen>endLen){ return 0ll; }
    return (cum[i-2*startLen+2]-cum[i-2*endLen]+mod)%mod;
}
int main(){
    int n; string s; cin>>n>>s;
    s.insert(s.begin(), '.');
    set<int> ridx,bidx;
    for(int i=1;i<=n;i++){ if(s[i]=='R') ridx.insert(i); if(s[i]=='B')bidx.insert(i); }

    vector<ll> dp(n+1,0); dp[0]=1ll;
    vector<ll> cum(n+3,0); cum[2]=1ll;
    for(int i=1;i<=n;i++){
        if(s[i]=='X' || s[i]=='B'){
            if(s[i]=='X') dp[i]=(dp[i]+dp[i-1])%mod;

            int lastRIdx=0;
            auto it1=ridx.lower_bound(i);
            if(it1==ridx.begin());
            else if (it1==ridx.end()&&ridx.size()==0);
            else{ it1--; lastRIdx=*it1; }

            int stopLen = min(i/2, i-lastRIdx);


            dp[i]=(dp[i]+solvecsum(i,1,stopLen,cum))%mod;

            bool ok=true;
            auto it2=bidx.lower_bound(i);
            if(it2==bidx.begin())ok=false;
            else if (it2==bidx.end()&&bidx.size()==0)ok=false;
            else it2--;

            if(ok){
                int lastEnd=0;
                while(it2!=bidx.begin()){
                    if((i-*it2)/2+1>stopLen)break;
                    int start=max(lastEnd+1,(i-*it2)/2+1);
                    int end=min(i-*it2, stopLen);
                    dp[i]=(dp[i]-solvecsum(i,start,end,cum)+mod)%mod;
                    lastEnd=end;
                    if(i-*it2>stopLen)break;
                    it2--;
                }
                if((i-*it2)/2+1<=stopLen){
                    int start=max(lastEnd+1,(i-*it2)/2+1);
                    int end=min(i-*it2, stopLen);
                    dp[i]=(dp[i]-solvecsum(i,start,end,cum)+mod)%mod;
                }
            }
        }
        cum[i+2]=(cum[i]+dp[i])%mod;
    }
    cout<<dp[n];
}
/*
*/