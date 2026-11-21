#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int n;
vector<vector<bool>> v; // 0 is right, 1 is down
vector<vector<int>> vals;
ll ans=0;

void setVals(int value, int i, int j){
    ans+=(value - vals[i][j]);
    vals[i][j]=value;
    if(i!=0 && v[i-1][j]) setVals(value, i-1, j);
    if(j!=0 && !v[i][j-1]) setVals(value, i, j-1);
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    cin>>n;
    v.resize(n);
    vals.resize(n+1);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            char c; cin>>c;
            if(c=='R') v[i].push_back(0);
            else v[i].push_back(1);
            vals[i].push_back(0);
        }
        int x; cin>>x;
        vals[i].push_back(x);
    }
    for(int i=0;i<n;i++){
        int x; cin>>x;
        vals[n].push_back(x);
    }
    vals[n].push_back(0);
    for(int j=0;j<n;j++) if(v[n-1][j]) setVals(vals[n][j], n-1,j);
    for(int i=0;i<n;i++) if(!v[i][n-1]) setVals(vals[i][n], i, n-1);
    cout<<ans<<'\n';
    int q; cin>>q;
    for(int query = 1; query <= q; query++){
        int i,j; cin>>i>>j;
        i--;j--;
        if(!v[i][j]) setVals(vals[i+1][j], i,j);
        else setVals(vals[i][j+1], i, j);
        v[i][j] = !v[i][j];
        cout<<ans<<'\n';
    }
}