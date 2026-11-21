#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

struct point{
    ll x,y, t;
};
double distBetween(pair<ll, ll> p1, pair<ll, ll> p2) {
    return sqrt(((double)p1.first - (double)p2.first) * ((double)p1.first - (double)p2.first) + 
                ((double)p1.second - (double)p2.second) * ((double)p1.second - (double)p2.second));
}
int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int G,n; cin>>G>>n;
    map<ll, pair<ll,ll>> m; // time, point
    vector<point> v;
    for(int i=0;i<G;i++){
        ll x,y,t;
        cin>>x>>y>>t;
        m[t] = mp(x,y);
    }
    for(int i=0;i<n;i++){
        ll x,y,t;
        cin>>x>>y>>t;
        v.push_back({x,y,t});
    }
    int ans=0;
    for(int i=0;i<n;i++){
        bool guilty=true;
        auto it = m.lower_bound(v[i].t);
        if(it!=m.end()){
            ll timeDiff = llabs(v[i].t - it->first);
            double dist = distBetween(it->second, mp(v[i].x, v[i].y));
            if(dist>(double)timeDiff) guilty = false;
        }
        if(it!=m.begin()){
            it--;
            ll timeDiff = llabs(v[i].t - it->first);
            double dist = distBetween(it->second, mp(v[i].x, v[i].y));
            if(dist>(double)timeDiff) guilty = false;
        }
        if(!guilty) {
            // printf("%d not guilty\n",i);
            ans++;
        }
    }
    cout<<ans;
    return 0;
}