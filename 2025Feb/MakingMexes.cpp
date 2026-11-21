#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
    int n; cin>>n;
    map<int,int> m;
    for(int i=0;i<n;i++){
        int x; cin>>x;
        m[x]++;
    }
    for(int i=0;i<=n;i++) if(m.find(i)==m.end())m[i]=0;
    int have=0;
    for(int i=0;i<=n;i++){
        int ans=0;
        int tHave = have;
        if(m[i]>0){
            ans+=m[i];
            tHave+=m[i];
        }
        ans+=max(0, i-tHave);
        cout<<ans<<'\n';
        if(m[i]>0)have++;
    }
}