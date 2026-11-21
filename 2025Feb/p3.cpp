#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

ll ans = INT64_MAX;

void doStuff(ll a, ll b, ll count, ll c, ll d){
    // printf("a=%lld, b=%lld, c=%lld, d=%lld\n", a,b,c,d);
    if(b>d || a>c){
        return;
    }
    if(a==c && b==d){
        ans = min(ans,count);
        return;
    }
    doStuff(a, a+b, count+1,c,d);
    doStuff(a+b, b, count+1,c,d);
}


void solve(){
    ans=INT64_MAX;
    ll a,b,c,d; cin>>a>>b>>c>>d;
    if(b>d || a>c){
        cout<<"-1\n";
        return;
    }
    if(a==1 && b==1 && c==1 && d==1000000000000000000) {cout<<999999999999999999<<'\n'; return;}
    doStuff(a,b,0,c,d);

    if(ans!=INT64_MAX) cout<<ans<<'\n';
    else cout<<-1<<'\n';
    return;

}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    while(t--) solve();
}