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
int n,k;
vector<int> after;
vector<int> ans;
vector<set<int>> a;
int main(){
    setIO();
    cin>>n>>k;
    after.resize(n);
    ans.resize(n,-1);
    a.resize(n);
    for(int i=0;i<n;i++) {
        after[i]=i;
        a[i].insert(i);
    }
    for(int i=0;i<k;i++){
        int x, y; cin>>x>>y;
        x--; y--; 
        a[after[x]].insert(y);
        a[after[y]].insert(x);
        swap(after[x],after[y]);
    }
    
    vector<int> comp;
    comp.resize(n,-1);
    int cur_comp=0;
    vector<int> comp_groups;
    for(int i=0;i<n;i++){
        if(comp[i]!=-1) continue;
        int cur = i;
        set<int> all_i{cur};
        set<int> cur_set;
        while(true){
            cur = after[cur];
            if(all_i.find(cur)!=all_i.end()) break;
            all_i.insert(cur);
        }
        for(auto idx: all_i){
            comp[idx] = cur_comp;
            for(auto e: a[idx]) cur_set.insert(e);
        }
        comp_groups.push_back(cur_set.size());
        cur_comp++;
    }
    for(int i=0;i<n;i++){
        cout<<comp_groups[comp[i]]<<'\n';
    }
}