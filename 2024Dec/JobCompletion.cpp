#include<bits/stdc++.h>
using namespace std;
using ll = long long;
void solve() {
    int n; cin>>n;
    vector<pair<ll,ll>> v(n);
    for(int i=0;i<n;i++) { ll s,t; cin>>s>>t; v[i]={s+t,t}; }
    sort(v.begin(), v.end());
    priority_queue<ll> pq; ll cur=0;
    for (auto [deadline, duration] :v) {
        cur+=duration;pq.push(duration);
        if(cur>deadline) { cur-=pq.top(); pq.pop(); }
    }
    cout<<pq.size()<<'\n';
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}