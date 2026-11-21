#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("radio.in", "r", stdin);
    freopen("radio.out", "w", stdout);
    int n,m; cin>>n>>m;
    pair<int,int> fj, bes; cin>>fj.first>>fj.second>>bes.first>>bes.second;
    string fjpath, bespath; cin>>fjpath>>bespath;
    vector<pair<int,int>> posfj(1), posbes(1);posfj[0]=fj; posbes[0]=bes;
    for(char c: fjpath){ pair<int,int> t={posfj.back().first+(c=='E'?1:0)+(c=='W'?-1:0), posfj.back().second+(c=='N'?1:0)+(c=='S'?-1:0)}; posfj.push_back(t); }
    for(char c: bespath){ pair<int,int> t={posbes.back().first+(c=='E'?1:0)+(c=='W'?-1:0), posbes.back().second+(c=='N'?1:0)+(c=='S'?-1:0)}; posbes.push_back(t); }
    vector<vector<int>> dp(n+1, vector<int>(m+1,INT32_MAX));
    dp[0][0]=0;
    for(int i=0;i<=n;i++){
        for(int j=0;j<=m;j++){
            if(i>0 && j>0) dp[i][j]=min(dp[i][j], dp[i-1][j-1]+(posfj[i].first-posbes[j].first)*(posfj[i].first-posbes[j].first)+(posfj[i].second-posbes[j].second)*(posfj[i].second-posbes[j].second));
            if(i>0) dp[i][j]=min(dp[i][j], dp[i-1][j]+(posfj[i].first-posbes[j].first)*(posfj[i].first-posbes[j].first)+(posfj[i].second-posbes[j].second)*(posfj[i].second-posbes[j].second));
            if(j>0) dp[i][j]=min(dp[i][j], dp[i][j-1]+(posfj[i].first-posbes[j].first)*(posfj[i].first-posbes[j].first)+(posfj[i].second-posbes[j].second)*(posfj[i].second-posbes[j].second));
        }
    }
    cout<<dp[n][m]<<'\n';
}