#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod =1e9+7;
int main(){
    int n,q,c; cin>>n>>q>>c;
    vector<int> v(n+1,0); // 1 -> 1st case, 2 -> 2nd case
    for(int i=0;i<q;i++) {
        int a,h; cin>>a>>h;
        for(int x=a+1;x<h;x++) v[x]=1;
        v[h]=2;
    }
    vector<vector<ll>> dp(n+1, vector<ll>(c+1,0));
    vector<ll> pref1, pref2;
    for(int i=0;i<=c;i++){
        if(i==0)dp[0][i]=1;
        if(!pref1.empty()){ pref1.push_back(pref1.back()+dp[0][i]);pref1.back()%=mod;}
        else pref1.push_back(dp[0][i]);
    }
    // for(auto e:pref1)cout<<e<<" ";cout<<'\n';
    for(int i=1;i<=n;i++){
        for(int j=0;j<=c;j++){
            if(v[i]==1 || v[i]==0){
                dp[i][j]+=dp[i-1][j]*j;
                dp[i][j]%=mod;
            } 
            if(v[i]==2 || v[i]==0){
                if(j>0)dp[i][j]+=pref1[j-1];
                dp[i][j]%=mod;
            }
            if(!pref2.empty()){ pref2.push_back(pref2.back()+dp[i][j]); pref2.back()%=mod;}
            else pref2.push_back(dp[i][j]);
        }
        pref1=pref2;
        pref2.clear();
    }
    // for(int i=0;i<=n;i++){
    //     cout<<"i="<<i<<": ";
    //     for(int j=0;j<=c;j++){
    //         cout<<dp[i][j]<<" ";
    //     }
    //     cout<<'\n';
    // }
    int ans=0;
    for(int i=0;i<=c;i++) { ans+=dp.back()[i];ans%=mod;}
    cout<<ans<<'\n';
    // cout<<dp.back().back()<<'\n';
}