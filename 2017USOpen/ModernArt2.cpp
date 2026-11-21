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
    setIO("art2");
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    v.insert(v.begin(),0); v.push_back(0);
    vector<int> stk;
    int ans=0;
    vector<bool> vis(n+1, false);
    vector<vector<int>> pop(n+1);
    for(int i=0;i<v.size();i++){
        while(!stk.empty() && vis[v[i]] && stk.back()!=v[i]){
            pop[v[i]].push_back(stk.back());
            stk.pop_back();
        }
        if(stk.empty() || v[i]!=stk.back()){
            if(vis[v[i]]){
                cout<<-1<<'\n';
                return 0;
            }
            vis[v[i]]=true;
            stk.push_back(v[i]);
        }
    }
    queue<pair<int,int>> q;q.push({0,0});
    vector<int> visited(n+1, false); visited[0]=true;
    while(!q.empty()){
        pair<int,int> x=q.front(); q.pop();
        ans=max(ans, x.second);
        for(auto e: pop[x.first]){
            if(!visited[e]){
                visited[e]=true;
                q.push({e, x.second+1});
            }
        }
    }
    cout<<ans<<'\n';
}