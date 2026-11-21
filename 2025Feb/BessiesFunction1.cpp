#include<bits/stdc++.h>
using namespace std;
using ll = long long;
vector<bool> visited;
vector<vector<int>> adj, bck;
vector<int> nxt;
vector<ll> c;
vector<vector<ll>> dp, dp2;
ll ans=0;
int root,n;
void dfs(int start){
    if(nxt[start]==start) root=start;
    visited[start]=true;
    for(auto e: adj[start]) if(!visited[e]) dfs(e);
}
pair<ll,ll> solveTree(int cur, int prev){
    ll ans1=0,ans2=0;
    queue<int>q;
    vector<int> order;
    for(auto e: bck[cur]){
        if(e==prev || e==cur)continue;
        q.push(e);
        order.push_back(e);
    }
    vector<int> leaves;
    while(!q.empty()){
        int x=q.front(); q.pop();
        if(bck[x].size()==0) leaves.push_back(x);
        for(auto e: bck[x]){
            if(e==x)continue;
            q.push(e);
            order.push_back(e);
        }
    }
    reverse(order.begin(),order.end());
    for(auto e: order){
        dp[e][0]=c[e];
        dp[e][1]=0;
        for(auto ee: bck[e]){
            dp[e][0]+=min(dp[ee][0], dp[ee][1]);
            dp[e][1]+=dp[ee][0];
        }
    }
    for(auto e: bck[cur]){
        if(e==prev||e==cur)continue;
        ans1+=min(dp[e][0],dp[e][1]);
        ans2+=dp[e][0];
    }
    return {ans1, ans2};
}


void doStuff(int start){
    root=-1;
    dfs(start);
    if(root==-1){
        int slow=nxt[start], fast=nxt[nxt[start]];
        while(slow!=fast){
            slow=nxt[slow];
            fast=nxt[nxt[fast]];
        }
        int cur=nxt[slow];
        start=slow;
        vector<int> order{start};
        while(cur!=start){
            order.push_back(cur);
            cur=nxt[cur];
        }
        reverse(order.begin(),order.end());
        cur=order[0];
        pair<ll,ll> t=solveTree(cur, order[1]);
        dp[cur][0]=c[cur]+t.first;
        dp[cur][1]=1e18;
        dp2[cur][0]=1e18;
        dp2[cur][1]=t.second;
        for(int idx=1;idx<order.size();idx++){
            cur =order[idx]; int nextone, prev;
            if(idx==order.size()-1)nextone=order[0];
            else nextone=order[idx+1];
            if(idx==0) prev=order[order.size()-1];
            else prev=order[idx-1];
            t=solveTree(cur, nextone);
            dp[cur][0]=c[cur]+t.first+min(dp[prev][0], dp[prev][1]);
            dp[cur][1]=t.second+dp[prev][0];
            dp2[cur][0]=c[cur]+t.first+min(dp2[prev][0], dp2[prev][1]);
            dp2[cur][1]=t.second+dp2[prev][0];
        }

        ll ans1=min(dp[order[order.size()-1]][0], dp[order[order.size()-1]][1]), ans2=dp2[order[order.size()-1]][0];
        ans+=min(ans1,ans2);
    }else{
        ans+=solveTree(root, -1).first;
    }


}

int main(){
    cin>>n;
    nxt.resize(n); c.resize(n); adj.resize(n); bck.resize(n); visited.resize(n,0); dp.resize(n,vector<ll>(2,0)); dp2.resize(n,vector<ll>(2,0));
    for(int i=0;i<n;i++){ cin>>nxt[i];  nxt[i]--; }
    for(int i=0;i<n;i++)cin>>c[i];
    for(int i=0;i<n;i++){
        adj[i].push_back(nxt[i]);
        adj[nxt[i]].push_back(i);
        bck[nxt[i]].push_back(i);
    }
    for(int i=0;i<n;i++){
        if(visited[i])continue;
        doStuff(i);
    }
    cout<<ans<<'\n';
}