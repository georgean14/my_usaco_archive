#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    int n; cin>>n;
    vector<int> _v(n),v(n);
    for(int i=0;i<_v.size();i++) cin>>_v[i];
    int minE=_v[0], minidx=0;
    for(int i=0;i<n;i++) if(_v[i]<minE) {minE=_v[i]; minidx=i;}
    minidx=n-(minidx+2);
    for(int i=0;i<n;i++) v[(i+minidx+1)%n]=_v[i];
    ll tot=0;
    for(int i=0;i<n;i++) tot+=v[i];
    vector<int> stk;
    stk.push_back(n-1);
    vector<pair<pair<int,int>,ll>> lose;
    for(int i=n-2;i>=0;i--){
        while(stk.size()>0 && v[stk.back()]>=v[i]) {
            int poppedE=stk.back();
            stk.pop_back();
            lose.push_back({{poppedE-(i+1)+1,stk.back()-poppedE}, v[poppedE]-v[stk.back()]});
        }
        stk.push_back(i); 
    }
    while(stk.size()>1) {
        int poppedE=stk.back();
        stk.pop_back();
        lose.push_back({{poppedE+1, stk.back()-poppedE}, v[poppedE]-v[stk.back()]});
    }
    vector<ll> exitTimes(n+5,0), enterTimes(n+5,0);
    for(auto& e: lose){
        enterTimes[e.first.second]+=e.second;
        exitTimes[e.first.second+e.first.first]+=e.second;
    }
    ll diff = 0;
    for(int i=1;i<=n;i++){
        diff-=exitTimes[i];
        diff+=enterTimes[i];
        tot-=diff;
        cout<<tot<<'\n';
    }
}