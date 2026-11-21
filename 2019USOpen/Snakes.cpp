#include<bits/stdc++.h>

using namespace std;
int dp[2][401][401];
int prevMin[2][401];

int main(){
    // freopen("snakes.in", "r", stdin);
    // freopen("snakes.out", "w", stdout);
    for(int i1=0;i1<401;i1++){
        prevMin[0][i1]=1e9;
        prevMin[1][i1]=1e9;
        for(int i2=0;i2<401;i2++){
            dp[0][i1][i2] = 1e9;
            dp[1][i1][i2] = 1e9;
        }
    }
    int n,k; cin>>n>>k;
    vector<int> v(n+1,0);
    for(int i=1;i<=n;i++)cin>>v[i];
    set<int> _s;
    for(int i=1;i<=n;i++)_s.insert(v[i]);
    int _i=0;
    map<int,int> valtoi,itoval;
    for(auto e: _s){ valtoi.insert({e, _i}); _i++; }
    for(auto e: valtoi){ itoval.insert({e.second, e.first}); }
    
    for(int i=1;i<=n;i++){
        if(v[i]>=v[1]) dp[0][0][valtoi[v[i]]]=v[i]-v[1];
        prevMin[0][0] = min(prevMin[0][0], dp[0][0][valtoi[v[i]]]);
    }
    for(int i=2;i<=n;i++){
        cout<<i<<" \n";
        for(int j=0;j<=k;j++){
            for(int s=0;s<_s.size();s++){
                if(itoval[s]<v[i])continue;
                dp[1][j][s]=min(dp[1][j][s], dp[0][j][s]+(itoval[s]-v[i]));
                if(j>0) dp[1][j][s] = min(dp[1][j][s], prevMin[0][j-1]+(itoval[s]-v[i]));
                prevMin[1][j] = min(prevMin[1][j], dp[1][j][s]);
            }
        
        }
        for(int i1=0;i1<401;i1++){
            prevMin[0][i1]=prevMin[1][i1];
            prevMin[1][i1]=1e9;
            for(int i2=0;i2<401;i2++){
                dp[0][i1][i2]=dp[1][i1][i2];
                dp[1][i1][i2] = 1e9;
            }
        }
    }
    
    int ans=1e9;
    for(int i=0;i<401;i++) ans=min(ans, dp[0][k][i]);
    cout<<ans<<'\n';
}