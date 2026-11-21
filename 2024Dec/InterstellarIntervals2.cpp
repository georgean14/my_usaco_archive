#include<bits/stdc++.h>
using namespace std;
int mod = 1e9+7;
int main(){
    int n; string s; cin>>n>>s;
    vector<int> dp(n+1,0),psum{0,0,1},rs, bs;; dp[0]=1;
    for(int i=0;i<n;i++){
        if(s[i]=='R') {rs.push_back(i); psum.push_back((psum[psum.size()-2])%mod); continue; }
        int marker=i,t=0; bool can =false;
        if((marker>0)&&(s[marker-1]=='X'||s[marker-1]=='R')) { can=true; }
        while((marker-(i-marker+1)>=0) && (rs.size()==0||marker>rs.back())){
            if(can){
                auto bit = lower_bound(bs.begin(), bs.end(), marker-(i-marker+1));
                int smallest,og_marker=marker;
                if(bit==bs.begin())smallest=0;
                else { bit--; smallest=*bit; smallest++;}
                if((smallest+i+1)%2==0){
                    marker = (smallest+i+1)/2;
                    if(rs.size()>0&&marker<=rs.back()) marker=rs.back()+1;
                }else{
                    marker = (smallest+i+2)/2;
                    if(rs.size()>0&&marker<=rs.back()) marker=rs.back()+1;
                }
                t+=(psum[og_marker-(i-og_marker+1)+2]-psum[marker-(i-marker+1)]+mod)%mod;t%=mod;
                marker--;can=false;
            }else{
                auto it = lower_bound(bs.begin(), bs.end(), marker-(i-marker+1));
                while((*it<marker)&&(marker-(i-marker+1)>=0)){
                    marker=*it;
                    it = lower_bound(bs.begin(), bs.end(), marker-(i-marker+1));
                }
                can=true;
            }
        }

        if(s[i]=='X') dp[i+1]=(dp[i]+t)%mod;
        else if(s[i]=='B') { bs.push_back(i); dp[i+1]=t; }
        psum.push_back((psum[psum.size()-2]+dp[i+1])%mod);
    }
    cout<<dp.back()<<'\n';
}