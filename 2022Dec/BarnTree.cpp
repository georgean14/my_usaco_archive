#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

struct ANS{
    int x, y;
    int amt;
};

vector<int> a;
vector<vector<int>> adj;
vector<ANS> ans;

int main(){
	// ios_base::sync_with_stdio(false);
    // cin.tie(0);

    int n; cin>>n;
    a.resize(n);
    adj.resize(n);
    for(int i=0;i<n;i++) cin>>a[i];
    ll targetll=0;
    for(int i=0;i<n;i++) targetll+=a[i];
    targetll/=n;
    int target = (int) targetll;
    for(int i=0;i<n-1;i++){
        int x,y; cin>>x>>y;
        x--;y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    for(int i=0;i<n;i++){
        if(adj[i].size()==1){ // its a leaf node
            if(a[i] == target){
                // leaf is done
            }
            else if(a[i] > target){
                ans.push_back({i, adj[i][0], a[i]-target});
                a[i]-=target;
                a[adj[i][0]]+=target;
            }
            else{
                
            }
        }
    }

}