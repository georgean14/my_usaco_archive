#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

ll n;
const ll _MOD = 1000000000+7;
vector<pair<ll,ll>> a;
map<ll, vector<ll>> keyX;
map<ll, vector<ll>> keyY;
int main(){
    setIO("triangles");
    cin>>n;
    for(ll i=0;i<n;i++){
        ll x,y; cin>>x>>y;
        a.push_back(mp(x,y));
        keyX[x].push_back(y);
        keyY[y].push_back(x);
    }
    ll ans=0;
    for(ll i=0;i<n;i++){
        ll x=0,y=0;
        for(auto e: keyX[a[i].first]) x+=llabs((ll)e - a[i].second);
        for(auto e: keyY[a[i].second]) y+=llabs((ll)e - a[i].first);
        ans+=x*y;
        ans=ans%_MOD;
    }
    cout<<ans;
}