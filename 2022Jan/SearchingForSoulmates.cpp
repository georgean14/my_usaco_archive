#include<bits/stdc++.h>

using namespace std;

using ll = long long;

ll solve(ll a, ll b){
    if(a==b) return 0;
    if(a>b){
        if(a%2==0) return 1+solve(a/2,b);
        else return 2+solve((a+1)/2,b);
    }else{
        if(b%2==0) return min(b-a, 1+solve(a,b/2));
        if(b%2==1) return min(b-a, 2+solve(a,(b-1)/2));
    }
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin>>n;
    for(int i=0;i<n;i++) {
        ll x,y; cin>>x>>y;
        cout<<solve(x,y)<<'\n';
    }
}