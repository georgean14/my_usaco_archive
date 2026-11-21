#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int ans[5001][5001], dp[5001][5001];
int main(){
    freopen("threesum.in","r", stdin);
    freopen("threesum.out","w", stdout);
    int n,q; cin>>n>>q;
    vector<int> v(n);
    for(int i=0;i<n;i++){ cin>>v[i]; v[i]+=1e6; }
    vector<int> freq(2e6+2,0);
    for(int i=0;i<n-2;i++){
        freq[v[i+1]]++;
        for(int j=i+2;j<n;j++){
            if(((3e6-v[i]-v[j])>=0)&&(3e6-v[i]-v[j]<freq.size())) ans[i][j]=freq[(3e6-v[i]-v[j])];
            freq[v[j]]++;
        }
        for(auto e: v) freq[e]=0;
    }
    for(int len=3;len<=n;len++){
        for(int i=0;i+len-1<n;i++){
            int j=i+len-1;
            dp[i][j]=dp[i+1][j]+dp[i][j-1]-dp[i+1][j-1]+ans[i][j];
        }
    }
    for(int i=0;i<q;i++){
        int a,b; cin>>a>>b;
        cout<<dp[a-1][b-1]<<'\n';
    }

}