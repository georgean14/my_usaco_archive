#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

vector<set<int>> adj,pointIn; // point in is all the leaves, point out is one element
vector<int> pointOut;
vector<int> dist;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin>>n;
    adj.resize(n+1);
    pointOut.resize(n+1,-1);
    pointIn.resize(n+1);
    dist.resize(n+1,0);
    for(int i=0;i<n;i++){
        int x; cin>>x;
        pointOut[i+1] = x;
        pointIn[x].insert(i+1);
        adj[i+1].insert(x);
        adj[x].insert(i+1);
    }
    queue<int> q;
    q.push(0);
    int curDist =0;
    while(!q.empty()){
        int front = q.front();
        q.pop();
        for(auto e : pointIn[front]){
            q.push(e);
            dist[e]=dist[front]+1;
        }
    }
    int leaves=0;
    for(auto e : pointIn) if(e.size()==0) leaves++;
    for(int i=0;i<leaves;i++){
        int leaf; cin>>leaf;
        int cur = pointOut[leaf];
        int prev = leaf;
        while(cur!=-1&&pointIn[cur].size()<=1) { prev = cur; cur = pointOut[cur]; }
        if(cur==-1){
            cout<<0<<'\n';
            continue;
        }
        pointIn[cur].erase(prev);
        cout<<dist[cur]+1<<'\n';
    }
}