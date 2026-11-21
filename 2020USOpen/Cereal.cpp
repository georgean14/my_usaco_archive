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

int n,m;
vector<pair<int,int>> v; // pair<fav cereal, 2nd fav cereal>
vector<int> cereal; //cereal[i] tells which cow owns the ith cereal, -1 means no cow wants it
vector<int> ans;
int cur_ans=1;

void give(int i, int cur_cereal){ // give cow i cur_cereal
    if(cereal[cur_cereal]==-1){
        cur_ans++;
        cereal[cur_cereal]=i;
        return;
    }
    if(i<cereal[cur_cereal]){
        if(v[cereal[cur_cereal]].second == cur_cereal){
            cereal[cur_cereal]=i;
            return;
        }else{
            int give_cow = cereal[cur_cereal];
            cereal[cur_cereal]=i;
            give(give_cow, v[give_cow].second);
        }
    }else return;
}

int main(){
    setIO("cereal");
    cin>>n>>m;
    cereal.resize(m,-1);
    ans.resize(n);
    for(int i=0;i<n;i++){
        int x,y; cin>>x>>y;
        x--;y--;
        v.push_back(mp(x,y));
    }
    ans[ans.size()-1]=1;
    cereal[v[n-1].first] = n-1;
    for(int i=n-2;i>=0;i--){
        //add back cow i
        //cow i will always get his first choice
        int cur_cereal = v[i].first;
        give(i, cur_cereal);
        ans[i]= cur_ans;
    }
    for(auto e: ans) cout<<e<<'\n';
    return 0;
}