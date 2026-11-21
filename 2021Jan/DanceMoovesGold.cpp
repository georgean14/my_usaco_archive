#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
    int n,k;ll m; cin>>n>>k>>m;
    vector<int> v(n);
    for(int i=0;i<n;i++)v[i]=i;
    vector<pair<int,int>> swaps;
    for(int i=0;i<k;i++){
        int a,b; cin>>a>>b;
        a--; b--;
        swap(v[a], v[b]);
        swaps.push_back(mp(a,b));
    }
    vector<int> go(n);
    for(int i=0;i<n;i++) go[v[i]]=i;
    
}