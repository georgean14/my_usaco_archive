#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int n,m;
vector<pair<ll, ll>> v;

void setIO(string name = "") {
	cin.tie(0)->sync_with_stdio(0); // see /general/fast-io
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin); // see /general/input-output
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

bool solve(ll d){
	int i=0;
	int c=2;
	ll lastCowPos = v[0].first;
	while(true){
		while(lastCowPos+d>v[i].second) {
			i++;
			if(i==v.size()) return false;
		}
		lastCowPos = max(lastCowPos+d,v[i].first);
		c++;
		if(i==v.size()){
			return false;
		}
		if(c==n+1) break;
	}
	return true;
}

int main(){
    setIO("socdist");
	cin>>n>>m;
	for(int i=0;i<m;i++) {
		ll a,b;
		cin>>a>>b;
		v.push_back(mp(a,b));
	}
	sort(v.begin(), v.end());
	ll left = 1;
	ll right = INT64_MAX;
	ll ans=0;
	int i=0;
	while(left<=right){
		ll mid = left+(right-left)/2;
		if(solve(mid)){
			ans = mid;
			left = mid+1;
		}else{
			right = mid-1;
		}
		i++;
		if(i>100) break;
	}
	cout<<ans<<endl;
    return 0;
}