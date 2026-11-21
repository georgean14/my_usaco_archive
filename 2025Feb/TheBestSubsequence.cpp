#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod=1e9+7;
ll mul(ll a, ll b) { return (a*b)%mod; }
ll exp(ll a, ll e) {
    if(e<0)return 0; 
    if(e==0) return 1;
    ll ans=exp(a,e/2);
    ans=mul(ans,ans);
    if (e%2) ans=mul(ans,a);
    return ans;
}
ll inv(ll b) { return exp(b, mod-2); }
ll divi(ll a, ll b) {
    ll t=inv(b);
    return (a*t)%mod;
}
int num1s(int l, int r,vector<pair<int,int>>& t,vector<int>& psum){
    if(l>r)return 0;
    int li=upper_bound(t.begin(),t.end(),make_pair(l,2))-t.begin(); li--; 
    int ri=upper_bound(t.begin(),t.end(),make_pair(r,2))-t.begin(); ri--; 
    int ans=psum[ri+1]-psum[li];
    if(t[ri].second==1) ans-=(t[ri+1].first-1-r);
    if(t[li].second==1) ans-=(l-t[li].first);
    return ans;
}
int bnum(int l, int r, vector<pair<int,int>>& t, vector<int>& psum, int n){
    int li=upper_bound(t.begin(),t.end(),make_pair(l,2))-t.begin(); li--; 
    int ri=upper_bound(t.begin(),t.end(),make_pair(r,2))-t.begin(); ri--; 
    ll tans;
    if(t[ri].second==0){
        int tlen=0;
        if(ri+1<t.size()) tlen = n+5+1-t[ri+1].first;
        tans=(psum[li]-psum[ri]+mod)%mod;
        tans=divi((ll)tans, exp(2, tlen));
    }
    if(t[ri].second==1){
        tans=(psum[li]-psum[ri+1]+mod)%mod;
        tans=divi((ll)tans, exp(2, n+5+1-t[ri+1].first));
    }
    if(t[ri].second==1) tans=(tans-(exp(2, t[ri+1].first-1-r)-1)+mod)%mod;
    int ed;
    if(ri+1<t.size()) ed=t[ri+1].first;
    else ed=n+6;
    tans=divi(tans, exp(2, ed-1-r));
    if(t[li].second==1) tans=(tans-mul(exp(2, r-l+1), exp(2, l-t[li].first)-1)+mod)%mod;
    return tans;
}

int main(){
    int n,m,q; cin>>n>>m>>q;
    map<int,int> coords;
    vector<pair<int,int>>flips(m);
    for(int i=0;i<m;i++){
        cin>>flips[i].first>>flips[i].second;
        coords[flips[i].first]++;
        coords[flips[i].second+1]++;
    }
    int cur=0;
    vector<pair<int,int>> t; t.push_back({0,cur});
    for(auto e: coords){ cur+=e.second; if(cur%2!=t.back().second) t.push_back({e.first, cur%2}); }
    vector<int> psum{0};
    for(int i=0;i<t.size();i++){
        if(t[i].second==1) psum.push_back(psum.back()+t[i+1].first-t[i].first);
        else psum.push_back(psum.back());
    }
    vector<int> binarypsum{0};
    int len=0;
    for(int i=t.size()-1;i>=0;i--){
        int tlen=0;
        if(i<t.size()-1) tlen+=(t[i+1].first-t[i].first);
        else tlen+=(n+5-t[i].first+1);
        if(t[i].second==1){
            ll temp = exp(2,tlen)-1ll;
            temp=mul(temp, exp(2,len));
            binarypsum.push_back((temp+binarypsum.back())%mod);
        }else binarypsum.push_back(binarypsum.back());
        len+=tlen;
    }
    reverse(binarypsum.begin(),binarypsum.end());
    for(int qq=0;qq<q;qq++){
        int left,right,k; cin>>left>>right>>k;
        int l=left,r=right;
        int ans=-1;
        while(l<=r){
            int mid = l+(r-l)/2;
            int val=num1s(left, mid-1, t,psum)+right-mid+1;
            if(val==k){ ans=mid;break; }
            if(val<k) r=mid-1;
            else l=mid+1;
        }
        if(ans==-1) cout<<(exp(2, k)-1+mod)%mod<<'\n';
        else{
            int tans = bnum(ans, right, t,binarypsum,n);
            tans=(tans+mul(exp(2,num1s(left,ans-1,t,psum))-1, exp(2, right-ans+1)))%mod;
            cout<<tans<<'\n'; 
        }
    }
}