#include<bits/stdc++.h>
using namespace std;
vector<int> check(int i,vector<vector<int>>input,int n){
    vector<int> inDeg(n,0);
    priority_queue<int,vector<int>, greater<int>>pq;
    vector<vector<int>> adj(n);
    for(int j=0;j<=i;j++){
        for(int k=1;k<input[j].size();k++){
            inDeg[input[j][k]]++;
            adj[input[j][k-1]].push_back(input[j][k]);
        }
    }
    for(int j=0;j<inDeg.size();j++) if(inDeg[j]==0) pq.push(j);
    vector<int> ans;
    while(!pq.empty()){
        int elem = pq.top();
        pq.pop();
        ans.push_back(elem);
        for(auto e: adj[elem]){
            inDeg[e]--;
            if(inDeg[e]==0) pq.push(e);
        }
    }
    return ans;
}
int main(){
    freopen("milkorder.in", "r", stdin);
    freopen("milkorder.out", "w", stdout);
    int n,m; cin>>n>>m;
    vector<vector<int>> input(m);
    for(int i=0;i<m;i++){
        int nn; cin>>nn;
        vector<int> tv(nn);
        for(int j=0;j<nn;j++) cin>>tv[j];
        for(int j=0;j<nn;j++) tv[j]--;
        input[i]=tv;
    }
    int l=0,r=m-1;
    vector<int> ans;
    while(l<=r){
        int md = l+(r-l)/2;
        vector<int> ma = check(md,input,n);
        if(ma.size()==n){
            l=md+1;
            ans=ma;
        }else r=md-1;
    }
    for(int i=0;i<ans.size()-1;i++)cout<<ans[i]+1<<" ";
    cout<<ans.back()+1;
}