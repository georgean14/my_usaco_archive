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

vector<vector<int>> adj;
vector<int> comp;
string breed;
int cur_comp;

void dfs(int i, char cur_breed){
    if(breed[i]!=cur_breed || comp[i]!=-1) return;
    comp[i]=cur_comp;
    for(auto e: adj[i]) dfs(e, cur_breed);
}

int main(){
    setIO("milkvisits");
    int n,m;cin>>n>>m;
    cin>>breed;
    adj.resize(n);
    comp.resize(n,-1);

    for(int i=0;i<n-1;i++){
        int x,y; cin>>x>>y;
        x--;y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    for(int i=0;i<n;i++){
        if(comp[i]!=-1) continue;
        dfs(i, breed[i]);
        cur_comp++;
    }

    for(int i=0;i<m;i++){
        int a,b;
        char c;
        cin>>a>>b>>c;
        a--; b--;
        if(comp[a]!=comp[b] || breed[a]==c) cout<<1;
        else cout<<0;
    }

}