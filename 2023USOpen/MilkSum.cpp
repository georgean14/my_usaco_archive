#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int findNewIdx(ll val, vector<ll>& v){
    int l = 0, r = v.size()-1;
    int ans;
    while(l<=r){
        int mid = l+(r-l)/2;
        if(v[mid]<val){//false
            l=mid+1;
        }else{
            r=mid-1;
            ans = mid;
        }
    }
    return ans;
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin>>n;
    vector<ll> original(n);
    for(int i=0;i<n;i++) cin>>original[i];

    vector<ll> v(n);
    v=original;
    sort(v.begin(), v.end());

    map<ll,int> toIdx;
    for(int i=0;i<n;i++) toIdx[v[i]] = i;

    ll curAns=0;
    for(int i=0;i<n;i++) curAns += (i+1)*v[i];

    vector<ll> vsum(n+1,0);
    for(int i=1;i<=n;i++){
        vsum[i] = vsum[i-1] + v[i-1];
    }

    int q; cin>>q;
    for(int qeury=0;qeury<q;qeury++){
        int inputI;
        ll j;
        cin>>inputI>>j;
        inputI--;

        ll value = original[inputI];
        int i = toIdx[value];
        int newI = findNewIdx(j, v);

        ll ans = curAns;
        ans-=value*(i+1);
        ans+=j*(newI+1);
        if(newI>i){
            ans -= vsum[newI] - vsum[i+1];
            ans -= j;
        }else if(newI<i){
            ans += vsum[i] - vsum[newI];
        }
        cout<<ans<<'\n';
    }
}