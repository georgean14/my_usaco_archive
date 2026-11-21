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

int n,k;
vector<int> a;
set<int> sortedMod12;

bool customsort(pair<int,int> p1, pair<int,int> p2){
    if(p1.first==p2.first) return p1.second>p2.second;
    return p1.first>p2.first;
}

int main(){
    setIO();
    cin>>n>>k;
    k--;
    a.resize(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    sort(a.begin(), a.end());
    for(int i=0;i<n;i++){
        a[i] = (int)ceil((double)a[i]/12);
        sortedMod12.insert(a[i]);
    }
    a.clear();
    a.push_back(0);
    for(auto e: sortedMod12) a.push_back(e);

    vector<pair<int,int>> dist; //pair<dist, idx> IDX IS THE ONE BEFORE
    for(int i=0;i<a.size()-1;i++) dist.push_back(mp(a[i+1]-a[i]-1,i));

    sort(dist.begin(), dist.end(), customsort);

    unordered_set<int> removal;

    for(auto e: dist){
        if(k==0) break;
        removal.insert(e.second);
        k--;
    }
    ll ans=0;
    int prev=a[a.size()-1];
    for(int i=a.size()-2;i>=0;i--){
        if(removal.find(i)!=removal.end()){
            ans+=(prev - a[i+1] + 1)*12;
            prev = a[i];
        }
    }
    ans+=prev*12;
    cout<<ans;

}