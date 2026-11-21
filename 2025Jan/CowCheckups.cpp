#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin>>n;
    vector<int> v(n), target(n);

    map<int, set<int>> m; // <value, the indexes where it appears>

    for(int i=0;i<n;i++) cin>>v[i];
    for(int i=0;i<n;i++) cin>>target[i];

    for(int i=0;i<n;i++) m[v[i]].insert(i);

    ll ans=0;

    for(int i=0;i<n;i++){
        if(m.find(target[i])==m.end()) continue;
        //n-i-1 elements on right side
        for(auto e : m[target[i]]){
            if(e==i){ // there are e elements on left side, n-e-1 elements on right side
                ans+=((e)*(e+1))/2;
                ans+=((n-e-1)*(n-e))/2;
                ans+=min(e, n-e-1)+1;
            }else{
                int smaller_i = min(e,i);
                int larger_i = max(e,i);
                // there are smaller_i elements on left side, n-larger_i-1 elements on right side
                ans+=min(smaller_i, n-larger_i-1)+1;
            }
        }
    }
    cout<<ans;
    return 0;
}