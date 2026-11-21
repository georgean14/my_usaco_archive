#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct seg{ pair<ll,ll>p1,p2; };
ll cross(pair<ll,ll> a, pair<ll,ll> b, pair<ll,ll> c) {
    return (b.first-a.first)*(c.second-a.second)-(b.second-a.second)*(c.first-a.first);
}
bool intersect(seg a, seg b){
    ll c1 = cross(a.p1,a.p2,b.p1);
    ll c2 = cross(a.p1,a.p2,b.p2);
    ll c3 = cross(b.p1,b.p2,a.p1);
    ll c4 = cross(b.p1,b.p2,a.p2);

    return ((c1>0&&c2<0)||(c1<0&&c2>0)) && ((c3>0&&c4<0)||(c3<0&&c4>0));
}
bool solve(int n, vector<pair<int,int>> v){
    vector<seg> segs;
    segs.push_back({v[0],v[1]});
    segs.push_back({v[0],v[2]});
    segs.push_back({v[1],v[2]});
    for(int i=3;i<n;i++){
        vector<seg> newsegs;
        for(int j=0;j<i;j++){
            seg tseg = {v[j],v[i]};
            bool f=true;
            for(auto e: segs){
                if(intersect(tseg, e)) f=false;
            }
            if(f){
                newsegs.push_back(tseg);
                // cout<<"adding segment "<<i<<", "<<j<<'\n';
            }
        }
        if(newsegs.size()!=3)return 0;
        for(auto e:newsegs)segs.push_back(e);
        // for(auto e:newsegs)printf("(%d,%d), (%d,%d) | ", e.p1.first,e.p1.second, e.p2.first, e.p2.second);cout<<'\n';
    }
    // cout<<"returning true for: ";
    // for(auto e: v)cout<<"( "<<e.first<<", "<<e.second<<") ";cout<<'\n';
    return true;
}
int main(){
    int n; cin>>n;
    vector<pair<int,int>> v(n);
    for(int i=0;i<n;i++)cin>>v[i].first>>v[i].second;
    sort(v.begin(),v.end());
    int ans=0;
    do{
        // for(auto e: v)cout<<"( "<<e.first<<", "<<e.second<<") ";cout<<'\n';
        ans+=solve(n,v);
        // c++;
    }while (next_permutation(v.begin(),v.end()));
    cout<<ans<<'\n';
}