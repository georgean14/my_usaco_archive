#include<bits/stdc++.h>
using namespace std;
using ll= long long;
const ll mod = 1e9+7;
int main(){
    ll finalans=0;
    int n,a,b; ll d;cin>>n>>d>>a>>b;
    vector<ll> _v(n),v;
    for(int i=0;i<n;i++)cin>>_v[i];
    sort(_v.begin(),_v.end(), greater<ll>());
    while(_v.size()>a){finalans+=(_v.back()*_v.back()); finalans%=mod; _v.pop_back();}
    v=_v;
    for(int i=0;i<a;i++)v[i]+=d;
    int big=0, small=0; ll largestElem = v[0];
    for(int i=1;i<a;i++){if(v[i]!=v[i-1])break; small=i; }
    d=(b)*d;
    while(d>0){
        ll amtDec=largestElem-_v[big];
        if(big<a && small<a-1) amtDec=min(largestElem-_v[big], largestElem-v[small+1]);
        ll maxDec = d/(small-big+1),decAmt = min(maxDec, amtDec);
        if(decAmt==0)break;
        largestElem-=decAmt;
        d-=((small-big+1)*decAmt);
        while(big<a && largestElem==_v[big])big++;
        while(small<a-1 && largestElem==v[small+1]) small++;
    }
    for(int i=0;i<a;i++){
        if(i<big) {finalans+=(_v[i]*_v[i]); finalans%=mod; }
        else if(i>small) {finalans+=(v[i]*v[i]); finalans%=mod; }
        else{
            if(d>0){ d--; finalans+=((largestElem-1)*(largestElem-1)); finalans%=mod; }
            else finalans+=((largestElem)*(largestElem)); finalans%=mod;
        }
    }
    cout<<finalans<<'\n';
}