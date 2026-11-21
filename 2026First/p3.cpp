#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod = 1e9+7;
 
ll mul(ll a, ll b) { return (a*b)%mod; }

ll exp(ll a, ll e) {
    if(e==0) return 1;
    ll ans = exp(a,e/2);
    ans=mul(ans,ans);
    if(e%2) ans=mul(ans, a);
    return ans;
}
int main(){
    int n,d; cin>>n>>d;
    vector<pair<ll,bool>> v(n);
    for(int i=0;i<n;i++)cin>>v[i].first>>v[i].second; // 1-> coach, 0-> student
    v.insert(v.begin(), {0,0});
    vector<vector<ll>> dp(n+1, vector<ll>(2, 0));
    int index=1;
    while(!v[index].second){
        index++;
    }
    vector<int> studentpsum(n+1,0);
    for(int i=1;i<=n;i++){
        // cout<<"i="<<i<<", v[i].second = "<<v[i].second<<'\n';
        // cout<<"gon add "<<((v[i].second)?(0):(1))<<'\n';
        studentpsum[i]=studentpsum[i-1]+((v[i].second)?(0):(1));
    }
    // for(auto e: studentpsum)cout<<e<<" ";cout<<'\n';
    dp[index][1]=1;
    // cout<<"index="<<index;
    for(int i=index+1;i<=n;i++){
        if(!v[i].second){ // student
            // cout<<"i = "<<i<<'\n';
            dp[i][0] = dp[i-1][0]+dp[i-1][1];
            dp[i][0]%=mod;
            ll ans=0;
            for(int j=1;j<i;j++){
                if(v[j].second && v[i].first-v[j].first<=d) { 
                    ans+=dp[j][1]*exp(2, studentpsum[i-1]-studentpsum[j-1]);
                    ans%=mod;
                }
            }
            dp[i][1]=ans;
        }else{
            dp[i][1]=dp[i-1][0]+dp[i-1][1]+1;
            dp[i][1]%=mod;
            dp[i][0]=dp[i-1][0]+dp[i-1][1];
            dp[i][0]%=mod;
        }
    }
    // for(int i=0;i<dp.size();i++){
    //     cout<<dp[i][0]<<" ";
    // }
    // cout<<'\n';
    // for(int i=0;i<dp.size();i++){
    //     cout<<dp[i][1]<<" "; 
    // }
    // cout<<'\n';
    cout<<dp[n][0]+dp[n][1]<<'\n';
}