#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct e{
    ll w; int l,r;
    bool operator<(const e&other) const{ return w>other.w; }
};
ll getTime(vector<ll>& v,vector<ll>& s, int i, int j){
    ll dist=v[j]-v[i],speed_sum=s[i]+s[j];
    return 2 * ((dist+speed_sum-1)/speed_sum)-(i%2==0);
}
void solve(){
    int n; cin>>n;
    vector<ll> v(n),s(n);
    for(int i=0;i<n;i++)cin>>v[i];
    for(int i=0;i<n;i++)cin>>s[i];
    priority_queue<e> pq;
    vector<bool> alive(n,1);
    vector<int> left(n,-1), right(n,-1);
    for(int i=0;i<n-1;i++){
        pq.push({getTime(v,s,i,i+1),i,i+1});
        left[i+1]=i; right[i]=i+1;
    }
    vector<ll> ans(n);
    for(int ii=0;ii<n/2;ii++){
        while(1){
            e x=pq.top(); pq.pop();
            if(!alive[x.l] || !alive[x.r])continue;
            if(right[x.l]!=x.r || left[x.r]!=x.l) continue;
            ans[x.l]=x.w;
            ans[x.r]=x.w;
            alive[x.l]=false; 
            alive[x.r]=false;
            int a = left[x.l], b = right[x.r];
            if(a!=-1) right[a]=b;
            if(b!=-1) left[b]=a;
            if(a!=-1 && b!=-1) pq.push({getTime(v,s,a, b),a, b});
            break;
        }
    }
    for(int i=0;i<ans.size()-1;i++) cout<<ans[i]<<" ";
    cout<<ans.back()<<'\n';
}

int main(){
    int t; cin>>t;
    while(t--)solve();
}