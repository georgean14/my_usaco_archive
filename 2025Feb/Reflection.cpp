#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
    int n,u; cin>>n>>u;
    vector<vector<int>> v(n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            char c; cin>>c;
            v[i].push_back((c=='.')?-1:1);
        }
    }
    int ans=0;
    for(int i=0;i<n/2;i++){
        for(int j=0;j<n/2;j++){
            int x=abs(v[i][j] + v[i][n-j-1] + v[n-i-1][j] + v[n-i-1][n-j-1]);
            if(x==0)ans+=2;
            if(x==2)ans+=1;
            if(x==4)ans+=0;
        }
    }
    cout<<ans<<'\n';
    for(int upd=0;upd<u;upd++){
        int i,j; cin>>i>>j;
        i--;j--;
        int x=abs(v[i][j] + v[i][n-j-1] + v[n-i-1][j] + v[n-i-1][n-j-1]);
        if(x==0)ans-=2;
        if(x==2)ans-=1;
        if(x==4)ans-=0;
        if(v[i][j]==-1) v[i][j]=1;
        else v[i][j]=-1;
        x=abs(v[i][j] + v[i][n-j-1] + v[n-i-1][j] + v[n-i-1][n-j-1]);
        if(x==0)ans+=2;
        if(x==2)ans+=1;
        if(x==4)ans+=0;
        cout<<ans<<'\n';
    }
}