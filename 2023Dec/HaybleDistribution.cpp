#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    int n,q,a,b; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    sort(v.begin(),v.end());
    vector<ll> front(n),behind(n);
    ll forw=0, backw=0;
    for(int i=0;i<n;i++){ forw+=(v.back()-v[i]); backw+=(v[i]-v[0]); }
    for(int i=n-1;i>=0;i--){ if(i!=n-1) forw-=(v[i+1]-v[i])*(i+1); front[i]=forw; }
    for(int i=0;i<n;i++){ if(i!=0) backw-=(v[i]-v[i-1])*(n-i); behind[i]=backw; }
    cin>>q;
    for(int query=0;query<q;query++){
        cin>>a>>b;
        ll idx = (((ll)b*n)+(a+b)-1)/(a+b)-1;
        cout<<(a*front[idx])+(b*behind[idx])<<'\n';
    }
}