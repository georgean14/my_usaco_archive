#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin>>n;
    vector<ll> v(n);
    for(int i=0;i<n;i++) cin>>v[i];
    ll minElem = INT64_MAX;
    for(int i=0;i<n;i++) minElem = min(minElem, v[i]);
    for(int i=0;i<n;i++) v[i]-=minElem;
    ll minL = minElem/4;
    ll ans = ((1+minElem)*(minElem))/2;
    sort(v.begin(), v.end());

    map<ll,int> m;
    for(int i=0;i<n;i++) m[v[i]]++;

    for(int i=v.size()-1;i>=0;i--){
        if(v[i]>minL){
            
        }
    }

}