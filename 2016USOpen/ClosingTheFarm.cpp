#include<bits/stdc++.h>

using namespace std;

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

vector<int> parent;
int components=0;

int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }

void dsumerge(int a, int b){
    a=find(a);
    b=find(b);
    if(a!=b){
        parent[a]=b;
        components--;
    }
}

int main(){
    setIO("closing");
    int n,m; cin>>n>>m;
    vector<vector<int>> adj(n);
    for(int i=0;i<m;i++){
        int a,b; cin>>a>>b;
        a--; b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> perm(n);
    for(int i=0;i<n;i++) { cin>>perm[i]; perm[i]--; }
    reverse(perm.begin(),perm.end());

    parent.resize(n);
    for(int i=0;i<parent.size();i++) parent[i]=i;

    vector<bool> ans(n);

    vector<int> activated(n,false);

    for(int i=0;i<n;i++){
        int cur = perm[i];
        activated[cur]=true;
        components++;
        for(auto e: adj[cur]){
            if(!activated[e])continue;
            dsumerge(cur,e);
        }
        ans[i] = (components==1)?1:0;
    }
    reverse(ans.begin(),ans.end());
    for(auto e: ans)cout<<((e)?("YES"):("NO"))<<'\n';
}