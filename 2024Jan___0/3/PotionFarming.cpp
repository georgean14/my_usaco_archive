#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

vector<vector<int>> adj;
unordered_map<int,unordered_set<int>> leafs;
vector<int> visited;

void dfs(int i, unordered_set<int>& t){
    visited[i]=true;
    t.insert(i);
    bool isLeaf= true;
    for(auto e: adj[i]){
        if(!visited[e]){
            dfs(e,t);
            isLeaf = false;
        }
    }
    if(isLeaf){
        leafs[i] = t;
    }
    t.erase(i);
}

int main(){
	// ios_base::sync_with_stdio(false);
    // cin.tie(0);
    int n; cin>>n;
    multiset<int> potions;
    vector<int> allPotions;
    adj.resize(n);
    visited.resize(n,false);
    for(int i=0;i<n;i++) {
        int x; cin>>x;
        allPotions.push_back(x);
    }
    for(int i=0;i<n-1;i++){
        int x,y; cin>>x>>y;
        x--; y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    unordered_set<int> t;
    dfs(0, t);

    int ans=0;

    // for(auto e: leafs){
    //     printf("leaf %d goes through: ", e.first);
    //     for(auto ee: e.second){
    //         cout<<ee<<" ";
    //     }
    //     cout<<endl;
    // }

    for(int i=0;i<leafs.size();i++){
        potions.insert(allPotions[i]);
    }

    for(auto e: leafs){
        for(auto ee : e.second){
            if(potions.find(ee)!=potions.end()){
                potions.erase(potions.lower_bound(ee));
                ans++;
                break;
            }
        }
    }

    cout<<ans;

}