#include<bits/stdc++.h>
using namespace std;
int main(){
    string s; cin>>s;
    int n=s.size(),sum=0, ans1=0,ans2=0;
    vector<int> v(n);
    for(int i=0;i<n;i++){ cin>>v[i]; sum+=v[i]; }
    vector<vector<int>> dp(6, vector<int>(2, -1e4)); dp[0][1]=0;
    for(int i=0;i<n;i++){
        bool f=false;
        if(s[i]=='b'){
            dp[1][1]=max(dp[1][1], dp[0][1]+v[i]);
            if(dp[1][1]!=-1e4)dp[1][0]=-1e4;
        }else if(s[i]=='e'){
            if(dp[1][0]!=-1e4) dp[2][0]=max(dp[2][0],dp[1][0]+v[i]);
            if(dp[1][1]!=-1e4){
                dp[2][1]=max(dp[2][1],dp[1][1]+v[i]);
                if(dp[2][1]!=-1e4)dp[2][0]=-1e4;
            }
            if(dp[5][0]!=-1e4){
                f=true;
                dp[0][1]=max(dp[0][1], max(dp[5][0]+v[i], dp[0][1]+v[i]));
                if(dp[0][1]!=-1e4)dp[0][0]=-1e4;
            }
            if(dp[5][1]!=-1e4){
                ans2++; f=true;
                dp[0][1]=dp[5][1]+v[i];
                dp[1][0]=dp[1][1]; dp[1][1]=-1e4;
                dp[2][0]=dp[2][1]; dp[2][1]=-1e4;
                dp[3][0]=dp[3][1]; dp[3][1]=-1e4;
                dp[4][0]=dp[4][1]; dp[4][1]=-1e4;
                dp[5][0]=dp[5][1]; dp[5][1]=-1e4;
            }
        }else if(s[i]=='s'){
            if(dp[3][0]!=-1e4)dp[4][0]=max(dp[4][0],dp[3][0]+v[i]);
            if(dp[3][1]!=-1e4){
                dp[4][1]=max(dp[4][1],dp[3][1]+v[i]);
                if(dp[4][1]!=-1e4)dp[4][0]=-1e4;
            }
            if(dp[2][0]!=-1e4)dp[3][0]=max(dp[3][0],dp[2][0]+v[i]);
            if(dp[2][1]!=-1e4){
                dp[3][1]=max(dp[3][1],dp[2][1]+v[i]);
                if(dp[3][1]!=-1e4)dp[3][0]=-1e4;
            }
        }else if (s[i]=='i'){
            if(dp[4][0]!=-1e4)dp[5][0]=max(dp[5][0],dp[4][0]+v[i]);
            if(dp[4][1]!=-1e4){
                dp[5][1]=max(dp[5][1],dp[4][1]+v[i]);
                if(dp[5][1]!=-1e4)dp[5][0]=-1e4;
            }
        }
        if(!f)dp[0][1]+=v[i];
    }
    cout<<ans2<<'\n';
    for(int i=0;i<6;i++) ans1=max(ans1, dp[i][1]);
    cout<<sum-ans1<<'\n';
}