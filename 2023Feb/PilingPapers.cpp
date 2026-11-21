#include<bits/stdc++.h>
using namespace std;
using ll=long long;
ll mod=1e9+7;
ll dp1[301][18][18][3], dp2[301][18][18][3];
void solve(int n,string target,vector<int>& v, ll dp[][18][18][3]){
    memset(dp, 0, 301*18*18*3*sizeof(ll));
    int d=target.size();
    if(target=="0")return;
    for(int i=0;i<n;i++){
        for(int l=0;l<d;l++){
            for(int r=l;r<d;r++){
                if(r==l){
                    if(v[i]==(target[l]-'0')) dp[i+1][l][r][1]+=2;dp[i+1][l][r][1]%=mod;
                    if(v[i]<(target[l]-'0')) dp[i+1][l][r][0]+=2;dp[i+1][l][r][0]%=mod;
                    if(v[i]>(target[l]-'0')) dp[i+1][l][r][2]+=2;dp[i+1][l][r][2]%=mod;
                }
                dp[i+1][l][r][0]+=dp[i][l][r][0]; dp[i+1][l][r][0]%=mod;
                dp[i+1][l][r][1]+=dp[i][l][r][1]; dp[i+1][l][r][1]%=mod;
                dp[i+1][l][r][2]+=dp[i][l][r][2]; dp[i+1][l][r][2]%=mod;
                if(v[i]==(target[l]-'0') && (l+1<d)) { 
                    dp[i+1][l][r][0]+=dp[i][l+1][r][0]; dp[i+1][l][r][0]%=mod;
                    dp[i+1][l][r][1]+=dp[i][l+1][r][1]; dp[i+1][l][r][1]%=mod;
                    dp[i+1][l][r][2]+=dp[i][l+1][r][2]; dp[i+1][l][r][2]%=mod;
                }else if(v[i]<(target[l]-'0')&&(l+1<d)){
                    dp[i+1][l][r][0]+=dp[i][l+1][r][0]; dp[i+1][l][r][0]%=mod;
                    dp[i+1][l][r][0]+=dp[i][l+1][r][1]; dp[i+1][l][r][0]%=mod;
                    dp[i+1][l][r][0]+=dp[i][l+1][r][2]; dp[i+1][l][r][0]%=mod;
                }else if(v[i]>(target[l]-'0')&&(l+1<d)){
                    dp[i+1][l][r][2]+=dp[i][l+1][r][0]; dp[i+1][l][r][2]%=mod;
                    dp[i+1][l][r][2]+=dp[i][l+1][r][1]; dp[i+1][l][r][2]%=mod;
                    dp[i+1][l][r][2]+=dp[i][l+1][r][2]; dp[i+1][l][r][2]%=mod;
                }
                if(v[i]==(target[r]-'0') && (r-1>=0)) { 
                    dp[i+1][l][r][0]+=dp[i][l][r-1][0]; dp[i+1][l][r][0]%=mod; 
                    dp[i+1][l][r][1]+=dp[i][l][r-1][1]; dp[i+1][l][r][1]%=mod; 
                    dp[i+1][l][r][2]+=dp[i][l][r-1][2]; dp[i+1][l][r][2]%=mod; 
                } 
                else if(v[i]<(target[r]-'0') && (r-1>=0)) { 
                    dp[i+1][l][r][0]+=dp[i][l][r-1][0]; dp[i+1][l][r][0]%=mod; 
                    dp[i+1][l][r][0]+=dp[i][l][r-1][1]; dp[i+1][l][r][0]%=mod; 
                    dp[i+1][l][r][2]+=dp[i][l][r-1][2]; dp[i+1][l][r][2]%=mod;
                }
                else if(v[i]>(target[r]-'0') && (r-1>=0)) { 
                    dp[i+1][l][r][0]+=dp[i][l][r-1][0]; dp[i+1][l][r][0]%=mod; 
                    dp[i+1][l][r][2]+=dp[i][l][r-1][1]; dp[i+1][l][r][2]%=mod; 
                    dp[i+1][l][r][2]+=dp[i][l][r-1][2]; dp[i+1][l][r][2]%=mod; 
                }
            }
        }
    }
}
int main(){
    int n; ll a,b; cin>>n>>a>>b; a--;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<vector<ll>> ansadd(n,vector<ll>(n,0)),anssub(n,vector<ll>(n,0));
    string bstr=to_string(b),astr=to_string(a);
    for(int i=0;i<n;i++){
        solve(n-i,bstr,v,dp1); solve(n-i,astr,v,dp2);
        for(int j=0;j<(n-i);j++){
            ansadd[i][i+j]+=dp1[j+1][0][bstr.size()-1][0]; ansadd[i][i+j]%=mod;
            ansadd[i][i+j]+=dp1[j+1][0][bstr.size()-1][1]; ansadd[i][i+j]%=mod;
            for(int k=0;k<bstr.size()-1;k++) {
                ansadd[i][i+j]+=dp1[j+1][0][k][0]; ansadd[i][i+j]%=mod;
                ansadd[i][i+j]+=dp1[j+1][0][k][1]; ansadd[i][i+j]%=mod;
                ansadd[i][i+j]+=dp1[j+1][0][k][2]; ansadd[i][i+j]%=mod;
            }
            anssub[i][i+j]+=dp2[j+1][0][astr.size()-1][0]; anssub[i][i+j]%=mod;
            anssub[i][i+j]+=dp2[j+1][0][astr.size()-1][1]; anssub[i][i+j]%=mod;
            for(int k=0;k<astr.size()-1;k++) {
                anssub[i][i+j]+=dp2[j+1][0][k][0]; anssub[i][i+j]%=mod;
                anssub[i][i+j]+=dp2[j+1][0][k][1]; anssub[i][i+j]%=mod;
                anssub[i][i+j]+=dp2[j+1][0][k][2]; anssub[i][i+j]%=mod;
            }
        }
        v.erase(v.begin());
    }
    int q; cin>>q;
    for(int i=0;i<q;i++){
        int aa,bb; cin>>aa>>bb;
        aa--;bb--;
        cout<<(ansadd[aa][bb]-anssub[aa][bb]+mod)%mod<<'\n';
    }
}