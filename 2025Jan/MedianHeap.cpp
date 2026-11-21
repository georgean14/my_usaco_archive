#include <bits/stdc++.h>
using namespace std;
using ll= long long;
int n;
vector<pair<ll,ll>> v;
ll oneNode(pair<ll,ll>& p, ll x, int op){
    if(p.first==x && (op==0)) return 0ll;
    else if(p.first>x && (op==2)) return 0ll;
    else if(p.first<x && (op==1)) return 0ll;
    else return p.second;
}
ll minx=1e18;
ll maxx=-1;
ll dofn(int node, ll x, int op, ll ogx, vector<vector<vector<ll>>>& dp);
ll solve(int curNode, ll x, int op,ll ogx, vector<vector<vector<ll>>>& dp){// op(0): =     op(1): <    op(2): >
    minx=min(minx, x); maxx=max(maxx, x);
    if(2*curNode>n){ // leaf
        return oneNode(v[curNode], x, op);
    }
    if(op==0){
        ll BL0 = dofn(2*curNode,x,0,ogx,dp), BL1=dofn(2*curNode,x,1,ogx,dp), BL2=dofn(2*curNode,x,2,ogx,dp);
        ll BR0 = dofn(2*curNode+1,x,0,ogx,dp), BR1=dofn(2*curNode+1,x,1,ogx,dp), BR2=dofn(2*curNode+1,x,2,ogx,dp);
        ll C0=oneNode(v[curNode],x,0), C1=oneNode(v[curNode],x,1), C2=oneNode(v[curNode],x,2);
        ll p1=  C0+BL1+BR2;
        ll p2=  C0+BL2+BR1;
        ll p3=  C1+BL0+BR2;
        ll p4=  C1+BL2+BR0;
        ll p5=  C2+BL0+BR1;
        ll p6=  C2+BL1+BR0;
        ll p7=  C0+BL0+BR0;
        ll p8=  C1+BL0+BR0;
        ll p9=  C0+BL1+BR0;
        ll p10= C0+BL0+BR1; 
        ll p11= C2+BL0+BR0;
        ll p12= C0+BL2+BR0;
        ll p13= C0+BL0+BR2;
        return min(p1,min(p2,min(p3,min(p4,min(p5,min(p6,min(p7,min(p8,min(p9,min(p10, min(p11,min(p12,p13))))))))))));
    }else if(op==1){
        ll p1= oneNode(v[curNode],x,1)+dofn(2*curNode,x,1,ogx,dp)+dofn(2*curNode+1,x-1,2,ogx,dp);
        ll p2= oneNode(v[curNode],x,1)+dofn(2*curNode,x-1,2,ogx,dp)+dofn(2*curNode+1,x,1,ogx,dp);
        ll p3= oneNode(v[curNode],x-1,2)+dofn(2*curNode,x,1,ogx,dp)+dofn(2*curNode+1,x,1,ogx,dp);
        ll p4= oneNode(v[curNode],x,1)+dofn(2*curNode,x,1,ogx,dp)+dofn(2*curNode+1,x,1,ogx,dp);
        return min(p1,min(p2,min(p3,p4)));
    }else{
        ll p1= oneNode(v[curNode],x,2)+dofn(2*curNode,x,2,ogx,dp)+dofn(2*curNode+1,x+1,1,ogx,dp);
        ll p2= oneNode(v[curNode],x,2)+dofn(2*curNode,x+1,1,ogx,dp)+dofn(2*curNode+1,x,2,ogx,dp);
        ll p3= oneNode(v[curNode],x+1,1)+dofn(2*curNode,x,2,ogx,dp)+dofn(2*curNode+1,x,2,ogx,dp);
        ll p4= oneNode(v[curNode],x,2)+dofn(2*curNode,x,2,ogx,dp)+dofn(2*curNode+1,x,2,ogx,dp);
        return min(p1,min(p2,min(p3,p4)));
    }
}
ll dofn(int node, ll x, int op, ll ogx, vector<vector<vector<ll>>>& dp){
    if(node>n) { return oneNode(v[node], x, op); }
    if(dp[x-ogx][node][op]==-1) dp[x-ogx][node][op]=solve(node, x, op, ogx, dp);
    return dp[x-ogx][node][op];
} 
int main(){
    cin>>n;
    v.resize(n);
    for(int i=0;i<n;i++)cin>>v[i].first>>v[i].second;
    v.insert(v.begin(), {-1,-1});
    int q; ll x; cin>>q;
    for(int i=0;i<q;i++){
        cin>>x;
        int power=0;
        while((1<<power)<=n)power++;

        vector<vector<vector<ll>>> dp(3, vector<vector<ll>>(n+1, vector<ll>(3,-1)));
        ll ans=solve(1, x,0,x-1,dp);
        cout<<ans<<'\n';
    }
    // cout<<"minx = "<<minx<<'\n';
    // cout<<"maxx = "<<maxx<<'\n';
}