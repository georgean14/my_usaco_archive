#include<bits/stdc++.h>
using namespace std;
void solve(){
    int n,m; cin>>n;
    vector<vector<int>> adj1(n);
    for(int i=0;i<n-1;i++){
        int a,b; cin>>a>>b; a--; b--;
        adj1[a].push_back(b);
        adj1[b].push_back(a);
    }

    vector<bool> hereEnd(n,false);

    cin>>m;
    vector<vector<int>> adj2(n);
    for(int i=0;i<m-1;i++){
        int a,b; cin>>a>>b; a--; b--;
        adj2[a].push_back(b);
        adj2[b].push_back(a);
        hereEnd[a]=true; hereEnd[b]=true;
    }

    for(auto e: hereEnd){
        if(e)cout<<"t ";
        else cout<<"f ";
        cout<<'\n';
    }
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}