#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    int n,ans=0; cin>>n;
    vector<vector<int>> v(n);
    for(int i=0;i<n-1;i++){
        for(int j=0;j<i;j++) v[i].push_back(0);
        v[i].push_back(1);
        for(int j=0;j<n-i-1;j++){
            char a; cin>>a;
            v[i].push_back(a-'0');
        }
    }
    vector<vector<int>> e(n, vector<int>(n,0));
    for(int len=1;len<n;len++){
        for(int i=0;i<n-len;i++){
            int t=0; for(int j=i+1;j<i+len;j++)t^=(e[i][j]*v[j][i+len]);
            if(v[i][i+len]!=t){ ans++; e[i][i+len]=1; e[i+len][i]=1; }
        }
    }
    cout<<ans;
}