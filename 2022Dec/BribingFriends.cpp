#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct e{ int p, m, ic; };
bool csort(e a, e b){
    return a.ic<b.ic;
}
int main(){
    int n,A,B; cin>>n>>A>>B;
    vector<e> v(n);
    for(int i=0;i<n;i++) cin>>v[i].p>>v[i].m>>v[i].ic;
    sort(v.begin(),v.end(),csort);
    v.insert(v.begin(), {0,0,0}); 
    vector<int> filler(A+B+1,-1);
    vector<vector<int>> dp(2, filler);
    dp[0][A+B]=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<=A+B;j++){
            if(dp[0][j]==-1) continue;
            if(j>A){
                if(v[i+1].ic<=j-A){ // can use ice cream
                    int moneyGained = (j-A)/v[i+1].ic;
                    int moneyNeededToBribe = v[i+1].m;
                    if(moneyGained>=moneyNeededToBribe){
                        dp[1][j-(v[i+1].ic*v[i+1].m)] = max(dp[1][j-(v[i+1].ic*v[i+1].m)], dp[0][j]+v[i+1].p);
                    }else{
                        moneyNeededToBribe-=moneyGained;
                        if(A-moneyNeededToBribe>=0) dp[1][A-moneyNeededToBribe] = max(dp[1][A-moneyNeededToBribe], dp[0][j]+v[i+1].p);
                    }
                    dp[1][j] = max(dp[1][j], dp[0][j]); // don't bribe
                }
                else{
                    dp[1][A] = max(dp[1][A], dp[0][j]); // don't bribe
                    if(A-v[i+1].m>=0) dp[1][A-v[i+1].m] = max(dp[1][A-v[i+1].m], dp[0][j]+v[i+1].p); // bribe
                }
            }
            if(j<=A){
                dp[1][j] = max(dp[1][j], dp[0][j]); // don't bribe
                if(j-v[i+1].m>=0) dp[1][j-v[i+1].m] = max(dp[1][j-v[i+1].m], dp[0][j]+v[i+1].p);
            }
        }
        dp[0]=dp[1];
        dp[1]=filler;
    }
    int ans=0;
    for(int i=0;i<=A+B;i++) ans=max(ans, dp[0][i]);
    cout<<ans<<'\n';
}