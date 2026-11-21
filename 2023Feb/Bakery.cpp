#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

struct Friend{
	ll c, m, waitTime;
};

int n;
long long originalCookie,originalMuffin;
vector<Friend> v;

void setIO(string name = "") {
	cin.tie(0)->sync_with_stdio(0); // see /general/fast-io
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin); // see /general/input-output
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

bool doStuff(ll money){
	ll cookieTime=0,muffinTime; // the time needed for cooking cookies and muffins
	ll left = max((ll)1,originalCookie - money);
	ll right = min(originalCookie, originalCookie + originalMuffin - money -1);
	for(int i=0;i<n;i++){
		ll a = v[i].c,b = v[i].m,c = v[i].waitTime;
		ll d= originalCookie + originalMuffin - money;

		if (b - a > 0) left = max(left, (-c + b * d + (b - a - 1))/(b-a));
		else if (a - b > 0) right = min(right, (c - b * d)/(a-b));
		else {
			if (a * d > c) return false;
		}
	}
	return left<=right;
}

void Solve(){
	cin>>n>>originalCookie>>originalMuffin;
	v.clear();
	for(int i=0;i<n;i++){
		ll c,m,waittime;
		cin>>c>>m>>waittime;
		v.push_back({c,m,waittime});
	}
	ll minMoney = 0;
	ll maxMoney = originalCookie+originalMuffin-2;
	ll ans=0;
	while(minMoney<=maxMoney){
		ll mid = minMoney+(maxMoney-minMoney)/2;
		//find first true in F..FT...T
		if(doStuff(mid)){
			ans = mid;
			maxMoney = mid-1;
		}else{
			minMoney = mid+1;
		}
	}
	cout<<ans<<endl;
}

int main(){
	int t; cin>>t;
	for(int i=0;i<t;i++) Solve();
    return 0;
    
}