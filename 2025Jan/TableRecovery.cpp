#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin>>n;
    vector<vector<int>> v(n);
    vector<vector<int>> ans(n);
    map<int,vector<int>> original; // what values occur key amount of times
    map<int,int> changed;
    map<int,int> m;
    map<int, vector<int>> adj;

    for(int x = 1; x<= n;x++){
        if(x==n) original[x].push_back(x+1);
        else{
            original[x].push_back(x+1);
            original[x].push_back(2*n-(x-1));
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int x; cin>>x;
            v[i].push_back(x);
            changed[x]=-1;
            if(m.find(x)!=m.end()) m[x]++;
            else m[x]=1;
        }
        ans[i].resize(n,-1);
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(adj.find(v[i][j])!=adj.end()){
                continue;
            }
            int occurances = m[v[i][j]];
            adj[v[i][j]].push_back(original[occurances][0]);
            if(original[occurances].size()==2) adj[v[i][j]].push_back(original[occurances][1]);
        }
    }

    for(auto e: adj){
        cout<<e.first<<" can turn into: ";
        for(auto ee: adj[e.first]) cout<<ee<<" ";
        cout<<endl;
    }

    for(auto e: changed){
        printf("%d changed to %d\n", e.first,e.second);
    }

    cout<<"------------ANS---------------\n";
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(j!=n-1) cout<<ans[i][j]<<" ";
            else cout<<ans[i][j];
        }
        cout<<'\n';
    }
}