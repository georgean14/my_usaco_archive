#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct ee{ ll len; bool axis; };
bool csort(ee a, ee b){ return a.len<b.len; }
int main(){
    freopen("fencedin.in", "r", stdin);
    freopen("fencedin.out", "w", stdout);
    ll a,b; int n,m; cin>>a>>b>>n>>m;
    vector<ll> x(n), y(m);
    for(int i=0;i<n;i++)cin>>x[i];
    for(int i=0;i<m;i++)cin>>y[i];
    x.push_back(a); x.push_back(0);
    y.push_back(b); y.push_back(0);
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());
    vector<ll> xaxis, yaxis;
    for(int i=1;i<x.size();i++) xaxis.push_back(x[i]-x[i-1]);
    for(int i=1;i<y.size();i++) yaxis.push_back(y[i]-y[i-1]);

    vector<ee> lines;
    for(int i=0;i<xaxis.size();i++) lines.push_back({xaxis[i], true});
    for(int i=0;i<yaxis.size();i++) lines.push_back({yaxis[i], false});
    sort(lines.begin(),lines.end(), csort);
    int horizC=n+1, vertC=m+1;
    bool firstAxis = lines[0].axis,bothAxesHit = false;
    ll ans=0;
    for(ee line : lines){
        if(bothAxesHit){
            if(line.axis){
                ans+=vertC*line.len;
                horizC--;
            }else{
                ans+=horizC*line.len;
                vertC--;
            }
        }else{  
            if(line.axis){
                ans+=m*line.len;
                horizC--;
            }else{
                ans+=n*line.len;
                vertC--;
            }
        }

        if(line.axis!=firstAxis && !bothAxesHit) bothAxesHit=true;
    }
    cout<<ans<<'\n';
}