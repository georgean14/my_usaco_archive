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

int main(){
    setIO("dishes");
    int n; cin>>n;
    vector<int> v(n); 
    for(int i=0;i<n;i++)cin>>v[i];
    map<int, vector<int>> stk;
    set<int> washed;
    int ans=n;
    for(int i=0;i<n;i++){
        auto it =stk.upper_bound(v[i]);
        if(it==stk.end()){
            stk.insert({v[i],{v[i]}});
            continue;
        }
        auto it2= washed.upper_bound(v[i]);
        if(it2!=washed.end()) { ans=i; break; }
        while(!it->second.empty() && it->second.back()<v[i]){
            auto it2= washed.upper_bound(it->second.back());
            if(it2!=washed.end()) { ans=i; break; }
            washed.insert(it->second.back());
            it->second.pop_back();
        }
        it->second.push_back(v[i]);
        if(ans!=n) break;
    }
    cout<<ans<<'\n';
} 