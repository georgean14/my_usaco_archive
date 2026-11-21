#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

struct waypoint{
    int end;
    ll difficulty, enjoyment;
};

void solve(){
    int n; cin>>n;
    vector<waypoint> v(n);
    for(int i=0;i<n;i++) cin>>v[i].end>>v[i].difficulty>>v[i].enjoyment;
    
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    while(t--)solve();
}