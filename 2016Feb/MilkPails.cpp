#include<bits/stdc++.h>
using namespace std;
#define mp(a,b) make_pair(a,b)
void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}
int main(){
    setIO("pails");
    int x,y,k,m; cin>>x>>y>>k>>m;
    set<pair<int,int>> possible;
    queue<pair<pair<int,int>,int>> q;
    possible.insert(mp(0,0));
    q.push(mp(mp(0,0),0));
    while(!q.empty()){
        pair<int,int> e = q.front().first;
        int amt = q.front().second;
        q.pop();
        if(amt == k)continue;
        if(possible.find(mp(e.first, y))==possible.end()){
            q.push(mp(mp(e.first, y),amt+1));
            possible.insert(mp(e.first, y));
        }
        if(possible.find(mp(x, e.second))==possible.end()){
            q.push(mp(mp(x, e.second),amt+1));
            possible.insert(mp(x, e.second));
        }
        if(possible.find(mp(e.first, 0))==possible.end()){
            q.push(mp(mp(e.first, 0),amt+1));
            possible.insert(mp(e.first, 0));
        }
        if(possible.find(mp(0, e.second))==possible.end()){
            q.push(mp(mp(0, e.second),amt+1));
            possible.insert(mp(0, e.second));
        }
        int transfer1 = min(x-e.first, e.second), transfer2 = min(e.first, y-e.second);
        pair<int,int> p1 = mp(e.first+transfer1, e.second-transfer1), p2 = mp(e.first-transfer2, e.second+transfer2);
        if(possible.find(p1)==possible.end()){
            q.push(mp(p1,amt+1));
            possible.insert(p1);
        }
        if(possible.find(p2)==possible.end()){
            q.push(mp(p2,amt+1));
            possible.insert(p2);
        }
    }
    int ans=INT32_MAX;
    for(auto e: possible) ans=min(ans, abs(m-(e.first+e.second)));
    cout<<ans<<'\n';
}