#include<bits/stdc++.h>

using namespace std;

using ll = long long;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin>>n;
    vector<ll> v(n);
    for(int i=0;i<n;i++) cin>>v[i];
    ll ans=0;
    stack<int> s;
    for(int i=n-1;i>=0;i--){
        while(!s.empty() && v[s.top()]<v[i]) s.pop();
        if(!s.empty()) ans+=s.top()-i+1;
        s.push(i);
    }
    reverse(v.begin(),v.end());
    while(!s.empty()) s.pop();
    for(int i=n-1;i>=0;i--){
        while(!s.empty() && v[s.top()]<v[i]) s.pop();
        if(!s.empty()) ans+=s.top()-i+1;
        s.push(i);
    }
    cout<<ans<<"\n";
}