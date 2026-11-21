#include<bits/stdc++.h>
using namespace std;
#define mp(a,b) make_pair(a,b)
void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}
int main(){
    setIO("dining");
    int n,m,k; cin>>n>>m>>k;
    vector<map<int,int>> adj(n);
    for(int i=0;i<m;i++){
        int a, b, c; cin>>a>>b>>c;
        adj[a-1].insert(mp(b-1, c));
        adj[b-1].insert(mp(a-1, c));
    }
    vector<int> yum(n,-1);
    vector<pair<int,int>> haybales;
    for(int i=0;i<k;i++){
        int a,b; cin>>a>>b;
        yum[a-1]=max(yum[a-1], b);
        haybales.push_back(mp(a-1,b));
    }
    vector<int> dist(n, INT32_MAX), dist2(n+1, INT32_MAX);
    dist[dist.size()-1]=0;
    dist2[dist2.size()-1]=0;
    priority_queue<pair<int,int>> pq;
    pq.push(mp(0, dist.size()-1));
    while(!pq.empty()){
        pair<int,int> e = pq.top();
        pq.pop();
        if(dist[e.second]!=INT32_MAX && e.second!=dist.size()-1) continue;
        dist[e.second]=0-e.first;
        for(auto next : adj[e.second]){
            if(dist[next.first]!=INT32_MAX) continue;
            pq.push(mp(0-(dist[e.second]+next.second),next.first));
        }
    }
    adj.push_back(map<int,int>());
    for(int i=0;i<haybales.size();i++) adj[n].insert(mp(haybales[i].first, dist[haybales[i].first]-haybales[i].second));
    while(!pq.empty()) pq.pop();
    pq.push(mp(0, dist2.size()-1));
    while(!pq.empty()){
        pair<int,int> e = pq.top();
        pq.pop();
        if(dist2[e.second]!=INT32_MAX && e.second!=dist2.size()-1) continue;
        dist2[e.second]=0-e.first;
        for(auto next : adj[e.second]){
            if(dist2[next.first]!=INT32_MAX) continue;
            pq.push(mp(0-(dist2[e.second]+next.second),next.first));
        }
    }
    for (int i=0; i<n-1; i++) cout << (dist2[i] <= dist[i]) << "\n";
}