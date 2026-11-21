#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll check(ll aVal, ll k,vector<pair<ll,ll>>& v,int n,vector<ll> b){
    for(int i=0;i<n;i++){
        if(aVal>v[i].first) continue;
        b[i]+=v[i].first-aVal;
        k-=v[i].first-aVal;
        if(k<0)return INT64_MAX;
    }
    unordered_map<ll,int> _m;
    for(int i=0;i<v.size();i++) _m[b[i]]++;
    vector<pair<ll,int>> cnt;
    for(auto& [aa,bb]: _m)cnt.push_back({aa,bb});
    sort(cnt.begin(),cnt.end(), greater<pair<ll,int>>());
    for(int i=cnt.size()-1;i>0;i--){
        if(k<(cnt.back().second*(cnt[i-1].first-cnt[i].first))) break;
        k-=(cnt.back().second*(cnt[i-1].first-cnt[i].first));
        int amt=cnt.back().second;
        cnt.pop_back();
        cnt.back().second+=amt;
    } 
    ll ans=cnt.back().first;
    ans+=(k/cnt.back().second);
    return (aVal-ans);
}
bool comp(pair<ll,ll> a, pair<ll,ll> b){ return a.second<b.second; }
void solve(){
    int n; ll k; cin>>n>>k;
    vector<pair<ll,ll>> v(n);
    for(int i=0;i<n;i++)cin>>v[i].first;
    for(int i=0;i<n;i++)cin>>v[i].second;
    vector<ll> b;
    for(int i=0;i<n;i++)b.push_back(v[i].second);
    ll l=-2e18, r=0;
    for(int i=0;i<n;i++) r=max(r, v[i].first);
    ll rt=r,lt=l;
    while(lt<=rt){
        ll mid=lt+(rt-lt)/2;
        if(check(mid,k,v,n,b)==INT64_MAX){ lt=mid+1; l=mid+1; }
        else rt=mid-1;
    }
    while (r-l>5) {
        ll m1=l+(r-l)/3,m2 =r-(r-l)/3;
        ll f1 = check(m1,k,v,n,b), f2 = check(m2,k,v,n,b);
        if(f1<f2)r=m2-1;
        else if(f1>f2)l=m1+1;
        else { l =m1; r=m2; }
    }
    ll best=check(l,k,v,n,b);
    for (ll x = l + 1; x <= r; x++) best = min(best, check(x,k,v,n,b));
    cout<<best<<'\n';
}

int main(){
    int t; cin>>t;
    while(t--)solve();
}