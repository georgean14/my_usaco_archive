#include <bits/stdc++.h>
using namespace std;
using ll = long long;
pair<int,ll> binsearch(vector<ll>& vpsum, vector<ll>& hpsum, int vi, int hi, ll d){
    int size_v = vpsum.size()-vi-1, size_h = hpsum.size()-hi-1;
    int sz = min(size_v, size_h);
    if(sz==0)return {0,d};
    int l=0, r=sz;
    int ans=0; ll ans1=0;
    while(l<=r){
        int mid = l+(r-l)/2;
        if((vpsum[vi+mid]-vpsum[vi]+hpsum[hi+mid]-hpsum[hi])<=d){
            ans=mid;
            ans1=d-(vpsum[vi+mid]-vpsum[vi]+hpsum[hi+mid]-hpsum[hi]);
            l=mid+1;
        }else r=mid-1;
    }
    return {ans, ans1};
}
int main(){
    int n,q; cin>>n>>q;
    vector<ll> _v,_h,v,h,vc, hc,vpsum{0}, hpsum{0};
    for(int i=0;i<n;i++){
        char c;ll x;  cin>>c>>x;
        if(c=='V') _v.push_back(x);
        else _h.push_back(x);
    }
    sort(_v.begin(),_v.end());
    sort(_h.begin(),_h.end());
    ll t=0;
    for(int i=0;i<_v.size()-1;i++){
        t+=(_v[i+1]-_v[i]);
        if(t%2==1){ v.push_back(t); t=0; }
    }
    t=0;
    for(int i=0;i<_h.size()-1;i++){
        t+=(_h[i+1]-_h[i]);
        if(t%2==1){ h.push_back(t); t=0; }
    }
    for(int i=0;i<v.size();i++) vpsum.push_back(vpsum.back()+v[i]);
    for(int i=0;i<h.size();i++) hpsum.push_back(hpsum.back()+h[i]);
    if(_v.size()>0) vc.push_back(_v[0]);
    if(_h.size()>0) hc.push_back(_h[0]);
    for(int i=1;i<_v.size();i++) if((_v[i]-_v[i-1])%2==1)vc.push_back(_v[i]);
    for(int i=1;i<_h.size();i++) if((_h[i]-_h[i-1])%2==1)hc.push_back(_h[i]);
    for(int query=0;query<q;query++){
        ll x,y,d; cin>>x>>y>>d;
        bool north=true;
        auto it1 = lower_bound(_v.begin(), _v.end(), x), it2 = lower_bound(_h.begin(), _h.end(),y);
        int x1 = it1-_v.begin(), y1 = it2-_h.begin();
        if(it1==_v.end()){ cout<<x+d<<" "<<y<<'\n'; continue; }
        if(it2==_h.end()){ cout<<x<<" "<<y+d<<'\n'; continue; }
        if (_v[x1]==x){
            if((_h[y1]-y)>=d){cout<<x<<" "<<y+d<<'\n'; continue;}
            else {d-=(_h[y1]-y); if((_h[y1]-y)%2==1) north=false; else north=true; y+=(_h[y1]-y); }
        }else{
            if((_v[x1]-x)>=d){cout<<x+d<<" "<<y<<'\n'; continue;}
            else {d-=(_v[x1]-x); if((_v[x1]-x)%2==1) north=false; else north=true; x+=(_v[x1]-x); }
        }
        auto it_x = upper_bound(vc.begin(),vc.end(), x), it_y = upper_bound(hc.begin(),hc.end(), y);
        int x_idx = it_x-vc.begin(), y_idx = it_y-hc.begin();
        if(north){
            if(it_y==hc.end()){ cout<<x<<" "<<y+d<<'\n'; continue; }
            if((hc[y_idx]-y)>=d){ cout<<x<<" "<<y+d<<'\n'; continue; }
            else { d-=(hc[y_idx]-y); y=hc[y_idx]; north=!north; }
        }else{
            if(it_x==vc.end()){ cout<<x+d<<" "<<y<<'\n'; continue; }
            if((vc[x_idx]-x)>=d){ cout<<x+d<<" "<<y<<'\n'; continue; }
            else { d-=(vc[x_idx]-x); x=vc[x_idx]; north=!north; }
        }        
        if(north){
            if(it_y==hc.end()){ cout<<x<<" "<<y+d<<'\n'; continue; }
            if((hc[y_idx]-y)>=d){ cout<<x<<" "<<y+d<<'\n'; continue; }
            else { d-=(hc[y_idx]-y); north=!north; }
        }else{
            if(it_x==vc.end()){ cout<<x+d<<" "<<y<<'\n'; continue; }
            if((vc[x_idx]-x)>=d){ cout<<x+d<<" "<<y<<'\n'; continue; }
            else { d-=(vc[x_idx]-x); north=!north; }
        }
        pair<int,ll> gets = binsearch(vpsum, hpsum, x_idx, y_idx,d);
        d=gets.second;
        x_idx+=gets.first; y_idx+=gets.first;
        if(north){
            if(y_idx+1<hc.size()){
                if(d>(hc[y_idx+1]-hc[y_idx])){
                    d-=(hc[y_idx+1]-hc[y_idx]);
                    y_idx++;
                    cout<<vc[x_idx]+d<<" "<<hc[y_idx]<<'\n';
                }else cout<<vc[x_idx]<<" "<<hc[y_idx]+d<<'\n';
            }else cout<<vc[x_idx]<<" "<<hc[y_idx]+d<<'\n';
        }
        else{
            if(x_idx+1<vc.size()){
                if(d>(vc[x_idx+1]-vc[x_idx])){
                    d-=(vc[x_idx+1]-vc[x_idx]);
                    x_idx++;
                    cout<<vc[x_idx]<<" "<<hc[y_idx]+d<<'\n';
                } else cout<<vc[x_idx]+d<<" "<<hc[y_idx]<<'\n';
            }else cout<<vc[x_idx]+d<<" "<<hc[y_idx]<<'\n';
        }
    }

}