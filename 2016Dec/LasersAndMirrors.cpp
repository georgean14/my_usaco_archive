#include<bits/stdc++.h>
using namespace std;
using ll=long long;
#define mp(a,b) make_pair(a,b)
int main(){
    freopen("lasers.in","r", stdin);
    freopen("lasers.out","w", stdout);
    int n; pair<ll,ll> start,end; cin>>n>>start.first>>start.second>>end.first>>end.second;
    map<ll, vector<ll>> x, y;
    map<pair<ll,ll>,int> m;
    m[start]=0;
    m[end]=1e8;
    for(int i=0;i<n;i++){
        ll a,b; cin>>a>>b;
        x[a].push_back(b);
        y[b].push_back(a);
        m[mp(a,b)]=1e8;
    }
    x[end.first].push_back(end.second);
    y[end.second].push_back(end.first);
    queue<pair<pair<ll,ll>,int>> q;
    q.push(mp(start,-1));
    while(!q.empty()){
        pair<ll,ll> p=q.front().first;
        int last = q.front().second;
        q.pop();
        if(last!=0){
            for(auto e: x[p.first]){
                if(m[p]+1<m[mp(p.first,e)]){
                    m[mp(p.first, e)]=m[p]+1;
                    q.push(mp(mp(p.first,e),0));
                }
            }
        }
        if(last!=1){
            for(auto e: y[p.second]){
                if(m[p]+1<m[mp(e,p.second)]){
                    m[mp(e, p.second)]=m[p]+1;
                    q.push(mp(mp(e,p.second),1));
                }
            }
        }
    }
    if(m[end]==1e8)cout<<-1<<'\n';
    else cout<<m[end]-1<<'\n';
}