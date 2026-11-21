#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int bnd(int val, vector<int>& v){
    int l=0,r=v.size()-1;
    int ans=v.size();
    while(l<=r){
        int m=l+(r-l)/2;
        if(v[m]<=val){ ans=m; l=m+1; }
        else r=m-1;
    }
    return ans;
}
int main(){
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    map<int,vector<int>> m;
    for(int i=0;i<n;i++) m[v[i]].push_back(i);
    vector<pair<pair<int,int>,int>> intervalans;
    vector<int> cum(n+2,0);
    for(auto& [val,pos]: m){
        int x=1;
        while(x<=n){
            int minx=INT32_MAX;
            int c=0,i=0;
            while(i<pos.size()){
                int n=bnd(pos[i]+x,pos);
                if(n+1<pos.size()) minx=min(minx, pos[n+1]-pos[i]);
                c++; i=n+1;
            }
            intervalans.push_back({{x,min(minx,n+1)}, c});
            x=minx;
        }
    }
    for(auto e: intervalans){
        cum[e.first.first]+=e.second;
        cum[e.first.second]-=e.second;
    }
    int ans=0;
    for(int i=1;i<=n;i++){ ans+=cum[i]; cout<<ans<<'\n'; }
}