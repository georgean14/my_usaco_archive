#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll dist (int i, int j, vector<pair<int,int>>& v){ 
    return 
    (((ll)v[i].first-v[j].first)*
    ((ll)v[i].first-v[j].first))+ 
    (((ll)v[i].second-v[j].second)*
    ((ll)v[i].second-v[j].second)); 
}
int main(){
    int n; cin>>n;
    vector<pair<int,int>> v(n);
    for(int i=0;i<n;i++)cin>>v[i].first>>v[i].second;
    sort(v.begin(),v.end());
    vector<vector<int>> adj(n);
    for(int i=0;i<n;i++){
        for(int j=i+1;j<=i+11 && j<n;j++) adj[i].push_back(j);
        for(int j=i+12;j<n;j++){
            if(v[j].first-v[i].first>50) break;
            adj[i].push_back(j);
        }
        for(int j=i-1;j>=i-11 && j>=0;j--) adj[i].push_back(j);
        for(int j=i-12;j>=0;j--){
            if(v[i].first-v[j].first>50) break;
            adj[i].push_back(j);
        }
    }
    vector<bool> connected(n, false);
    ll ans=0;
    priority_queue<pair<ll, int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    pq.push({0, 0});
    while(!pq.empty()){
        auto [cdist, node]=pq.top();
        pq.pop();
        if(connected[node]) continue;
        connected[node]=true;
        ans+=cdist;
        for(auto next : adj[node]) if(!connected[next]) pq.push({dist(next, node, v),next});
    }
    cout<<ans<<'\n';
}