#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int c,n;cin>>c>>n;
    vector<string> teams(n);
    vector<int> ans(n,0);

    for(int i=0;i<n;i++) cin>>teams[i];
    for(int i=0;i<c;i++){
        int g=0,h=0;
        for(int j=0;j<n;j++){
            if(teams[j][i] == 'G') g++;
            else h++;
        }
        for(int j=0;j<n;j++){
            if(teams[j][i] == 'G') ans[i]+=h;
            else ans[i]+=g;
        }
    }
    for(int i=0;i<n;i++) cout<<ans[i]<<'\n';
}