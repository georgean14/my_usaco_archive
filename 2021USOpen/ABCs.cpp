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

void solve(){
    int n; cin>>n;
    vector<int> v(n);
    set<int> elem;
    for(int i=0;i<n;i++) {
        cin>>v[i];
        elem.insert(v[i]);
    }
    sort(v.begin(), v.end());
    
    set<int> usable;

    for(int i=0;i<n;i++) usable.insert(v[i]);
    for(int i=0;i<n-1;i++) usable.insert(v[i+1]-v[i]);
    for(int i=0;i<n-2;i++) usable.insert(v[i+2]-v[i]);
    for(int i=0;i<n-3;i++) usable.insert(v[i+3]-v[i]);
    for(int i=0;i<n-4;i++) usable.insert(v[i+4]-v[i]);
    for(int i=0;i<n-5;i++) usable.insert(v[i+5]-v[i]);
    for(int i=0;i<n-6;i++) usable.insert(v[i+6]-v[i]);

    int ans=0;
    for(int a : usable){
        for(int b : usable){
            for(int c : usable){
                if(b<a || c<b || c<a) continue;
                set<int> endUp;
                if(find(v.begin(),v.end(), a)!=v.end()) endUp.insert(a);
                if(find(v.begin(),v.end(), b)!=v.end()) endUp.insert(b);
                if(find(v.begin(),v.end(), c)!=v.end()) endUp.insert(c);
                if(find(v.begin(),v.end(), a+b)!=v.end()) endUp.insert(a+b);
                if(find(v.begin(),v.end(), a+c)!=v.end()) endUp.insert(a+c);
                if(find(v.begin(),v.end(), b+c)!=v.end()) endUp.insert(b+c);
                if(find(v.begin(),v.end(), a+b+c)!=v.end()) endUp.insert(a+b+c);
                if(endUp==elem) ans++;
                
            }
        }
    }
    cout<<ans<<'\n';
}

int main(){
    setIO();
    int t; cin>>t;
    for(int i=0;i<t;i++) solve();
}