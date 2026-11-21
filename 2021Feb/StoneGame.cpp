#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6+5;
using ll = long long;
int main(){
    int n; cin>>n;
    vector<int> v(n);
    vector<ll> cnt(MAXN,0), cntpsum(MAXN,0);
    for(int i=0;i<n;i++) { cin>>v[i]; cnt[v[i]]++; }
    for(int x=1;x<MAXN;x++) cntpsum[x]=cntpsum[x-1]+cnt[x];
    ll ans=0;
    for(int x=1;x<=MAXN; x++){
        vector<ll> cur; vector<int> idxodds;
        for(int i=x;i<MAXN;i+=x){
            cur.push_back(cntpsum[min(i+x-1, MAXN-1)]-cntpsum[i-1]);
            if((cntpsum[min(i+x-1, MAXN-1)]-cntpsum[i-1])%2==1)idxodds.push_back((i/x)-1);
        }
        if(idxodds.size()==1 && (idxodds[0]==0)) ans+=cur[0];
        else if(idxodds.size()==2 && ((idxodds[1]-idxodds[0])==1)) ans+=cur[idxodds[1]];
    }
    cout<<ans<<'\n';
}