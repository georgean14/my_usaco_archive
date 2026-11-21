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

int n,input1, input2;
vector<int> original;
vector<vector<int>> adj;
vector<int> a;

void dfs(int i, int parent){
    a[i]++;
    if(a[i]==13) a[i]=1;
    int diff = 12-a[i];
    a[i]=12;
    a[parent]+=diff;
    if(a[parent]>12) a[parent]-=12;
    for(auto e: adj[i]) {
        if(e!=parent) {
            dfs(e, i);
            a[i]++;
        }
    }
    diff = 12-a[i];
    a[i]=12;
    a[parent]+=diff;
    if(a[parent]>12) a[parent]-=12;
}

bool check(int i){
    for(auto e: adj[i]) {
        dfs(e,i);
        a[i]++;
        if(a[i]>12) a[i]-=12;
    }
    if(a[i]==12 || a[i]==1) return true;
    return false;
}

int main(){
    setIO("clocktree");
    cin>>n; original.resize(n);
    adj.resize(n);
    for(int i=0;i<n;i++) cin>>original[i];
    for(int i=0;i<n-1;i++){
        cin>>input1>>input2;
        input1--; input2--;
        adj[input1].push_back(input2);
        adj[input2].push_back(input1);
    }
    int ans=0;
    for(int i=0;i<n;i++){
        a=original;
        if(check(i)) ans++;
    }
    cout<<ans;
}