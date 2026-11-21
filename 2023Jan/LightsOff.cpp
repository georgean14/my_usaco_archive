#include<bits/stdc++.h>
using namespace std;
int flip_range(int mask, int l, int r){
    int len=r-l+1;
    int x=((1<<len)-1)<<l;
    return mask^x;
}
int cycle_right(int mask, int n) { return (mask>>1)|((mask&1)<<(n-1)); }
int s2b(string s){ int x=0; for(int i=s.size()-1;i>=0;i--) x+=((s[i]=='0')?0:1)*(1<<(s.size()-1-i)); return x; }
int main(){
    int t, n; cin>>t>>n;
    vector<vector<bool>> dp(3*n+1, vector<bool>((1<<n), 0)); dp[0][0]=1;
    for(int i=1;i<=3*n;i++){
        for(int mask=0;mask<(1<<n); mask++){
            for(int offset=0;offset<n;offset++){
                int frommask=mask,rem=i%n;
                if((i/n)%2) frommask=flip_range(frommask, 0,n-1);
                if(rem){
                    int l=offset, r=(offset+rem-1)%n;
                    if(l<=r) frommask=flip_range(frommask, l,r);
                    else{
                        frommask=flip_range(frommask, 0,r);
                        frommask=flip_range(frommask, l,n-1);
                    }
                }
                if(dp[i-1][frommask])dp[i][mask]=1;
            }
        }
    }
    while(t--){
        string aa,bb; cin>>aa>>bb;
        int lights=s2b(aa), switches=s2b(bb),m=0;
        for(int i=0;i<=3*n;i++){
            if(dp[i][lights^m]){ cout<<i<<'\n'; break; }
            m^=switches;
            switches=cycle_right(switches,n);
        }
    }
}