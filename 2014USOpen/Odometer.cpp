#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int toInt(char c) {return (int)c-(int)'0';}
string toString(ll x){
    if(x==0)return "0"; string a="";
    while(x>0){ a.push_back((x%10)+'0'); x/=10; }
    reverse(a.begin(),a.end()); return a;
} 
ll solve(string s, int target, int target2=-1){
    int n=s.size();
    vector<vector<vector<vector<ll>>>> dp(n+1, vector<vector<vector<ll>>>(50, vector<vector<ll>>(2, vector<ll>(2,0))));
    dp[0][25][0][1]=1ll;
    for(int i=0;i<n;i++){
        for(int cnt=0;cnt<50;cnt++){
            for(int under=0; under<=1; under++){
                for(int is0=0; is0<=1; is0++){
                    if(dp[i][cnt][under][is0]==0) continue;
                    for(int digit=0;digit<=9;digit++){
                        if((is0==1)&&(digit==0)) { dp[i+1][cnt][1][is0]+=dp[i][cnt][under][is0]; continue; }
                        if(under==0 && toInt(s[i])<digit) continue;
                        if(digit==toInt(s[i])){
                            if(digit==target) dp[i+1][cnt+1][under][0]+=(dp[i][cnt][under][is0]);
                            else if((digit==target2) || (target2==-1)) dp[i+1][cnt-1][under][0]+=(dp[i][cnt][under][is0]);
                        }else{ 
                            if(digit==target) dp[i+1][cnt+1][1][0]+=(dp[i][cnt][under][is0]); // (cnt+1)>=20)
                            else if((digit==target2) || (target2==-1)) dp[i+1][cnt-1][1][0]+=(dp[i][cnt][under][is0]); //(cnt-1)>=20)
                            
                        }
                    }
                }
            }
        }
    }
    ll ans=0;
    if(target2==-1){
        for(int i=25;i<50;i++) ans+=max(0ll, dp[n][i][1][0]);
        for(int i=25;i<50;i++) ans+=max(0ll, dp[n][i][0][0]);
    }else{
        ans+=max(0ll, dp[n][25][0][0]);
        ans+=max(0ll, dp[n][25][1][0]);
    }
    return ans;
}

int main(){
    freopen("odometer.in", "r", stdin);
    freopen("odometer.out", "w", stdout);
    ll inta, intb; cin>>inta>>intb; inta--;
    string a=toString(inta), b=toString(intb);

    ll ans=0;
    for(int d=0;d<=9;d++) ans+=(solve(b,d)-solve(a,d)); 
    for(int d1=0;d1<=9;d1++) for(int d2=d1+1; d2<=9;d2++) ans-=((solve(b,d1, d2)-solve(a,d1,d2)));
    cout<<ans<<'\n';
}