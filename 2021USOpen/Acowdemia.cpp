#include<bits/stdc++.h>

using namespace std;

using ll = long long;

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

int n,_k,_l;
vector<int> _v;

bool check(int h){
    ll tot=0;
    for(int i=0;i<h;i++){
        if(h-_v[i]>_k) return false;
        tot+=max((ll)0, (ll)h-_v[i]);
    }
    if(tot>(ll)_k*(ll)_l) return false;
    return true;
}

int main(){
    setIO();
    cin>>n>>_k>>_l;
    _v.resize(n);
    for(int i=0;i<n;i++) cin>>_v[i];
    sort(_v.begin(),_v.end(), greater<int>());

    int r=n;
    int l=0;
    int ans=0;
    while(l<=r){
        int mid = l+(r-l)/2;
        if(check(mid)){
            ans = mid;
            l=mid+1;
        }else{
            r=mid-1;
        }
    }
    cout<<ans;
}