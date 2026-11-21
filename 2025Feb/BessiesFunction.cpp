#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll n;
vector<ll> v, cost;
vector<vector<ll>> to;
pair<ll,ll> solveTree(vector<ll> numbers, ll node){ // return { no self loop, self loop }
    if(to[node].size()==1) { return {0,0}; }
    queue<ll> q;
    vector<vector<ll>> dp(n,vector<ll>(2,0));
    for(auto e: numbers) if(to[e].size()==0) q.push(e);
    while(!q.empty()){
        ll x = q.front();
        q.pop();
        ll dp1=cost[x],dp0=0;
        for(auto e: to[x]){
            if(e==x)continue;
            dp1+=min(dp[e][1],dp[e][0]);
            dp0+=dp[e][1];
        }
        dp[x][1]=dp1; dp[x][0]=dp0;

        if(dp[v[x]][1]!=to[v[x]].size() && x!=node){
            dp[v[x]][1]++;
            if(dp[v[x]][1]==to[v[x]].size() || (v[x]==node && (dp[v[x]][1]==to[v[x]].size()-1))) q.push(v[x]);
        }
    }
    return { dp[node][0], dp[node][1]-cost[node] };
}
ll solveLoop(vector<ll> loop,vector<pair<ll,ll>> tree){
    vector<vector<vector<ll>>> dp(loop.size(), vector<vector<ll>>(2,vector<ll>(2,INT64_MAX)));
    // cout<<"solving tree from "<<loop[0]<<":\n";
    // for(auto e: treed[loop[0]])cout<<e<<" "; cout<<'\n';
    dp[0][1][1] = cost[loop[0]] + tree[0].second;
    dp[0][0][0] = 0+tree[0].first;
    // cout<<"first pair: " << dp[0][1][1]<<" "<<dp[0][0][0]<<'\n';
    for(ll i=1;i<loop.size();i++){
        dp[i][1][1] = min(dp[i-1][0][1], dp[i-1][1][1])+ cost[loop[i]]+tree[i].second;
        dp[i][0][1] = dp[i-1][1][1]+tree[i].first;
        dp[i][1][0] = min(dp[i-1][0][0], dp[i-1][1][0])+ cost[loop[i]]+tree[i].second;
        dp[i][0][0] = dp[i-1][1][0]+tree[i].first;
    }
    return min(dp[loop.size()-1][0][1], min(dp[loop.size()-1][1][1], dp[loop.size()-1][1][0]));
}
int main(){
    cin>>n;
    v.resize(n); cost.resize(n); to.resize(n);
    for(int i=0;i<n;i++){cin>>v[i];v[i]--;}
    for(int i=0;i<n;i++)cin>>cost[i];
    for(int i=0;i<n;i++) to[v[i]].push_back(i);

    vector<bool> vis(n,0);
    vector<vector<ll>> cc;
    for(ll i=0;i<n;i++){
        if(!vis[i]){
            vector<ll> comp;
            queue<ll> q;
            q.push(i);
            vis[i]=true;
            comp.push_back(i);
            while(!q.empty()){
                ll x=q.front(); q.pop();
                for(auto e: to[x]) if(!vis[e]){  vis[e]=true; q.push(e); comp.push_back(e); }
                if(!vis[v[x]]) { vis[v[x]]=true; q.push(v[x]); comp.push_back(v[x]); }
            }
            cc.push_back(comp);
        }
    }
    ll answer=0;
    for(auto nums: cc){
        ll loopStart;
        ll a=v[nums[0]], b=v[v[nums[0]]];
        while(a!=b){ a=v[a]; b=v[v[b]]; }
        if(v[a]==a){// self loop
            // cout<<"here selfloo\n";
            pair<ll,ll> t=solveTree(nums, a);
            answer+=t.second;
        }else{
            // cout<<"here not selfloop\n";
            loopStart=a;
            vector<ll> loopV;
            loopV.push_back(a);
            a=v[a];
            while(a!=loopStart){ loopV.push_back(a); a=v[a]; }
            
            vector<pair<ll,ll>> solvedTree(n);
            for(ll i=0;i<loopV.size();i++){
                vector<ll> leaves;
                queue<ll> q;
                for(auto e: to[loopV[i]]){
                    // if(elem.find(e)==elem.end()){ q.push(e); }
                }
                while(!q.empty()){
                    ll x=q.front(); q.pop();
                    if(to[x].size()==0) leaves.push_back(x);
                    for(auto e: to[x]) { q.push(e); } 
                }
                solvedTree[i] = solveTree(leaves,loopV[i]);
            }
            answer+=solveLoop(loopV, solvedTree);
        }
    }
    cout<<answer<<'\n';
}