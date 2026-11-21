#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

bool good1(vector<int> v, int n){
    int e = v[0];
    for(int i=1;i<n;i++) if(v[i]!=e) return false;
    return true;
}

bool good2(vector<int> v, int n, bool repped=false) {
    vector<int> wobegin, woend=v;
    int ee1=v[0], ee2 = v[n-1];
    for(int i=1;i<n;i++){
        if(v[i]!=ee1){
            ee1=-1;
            wobegin.push_back(v[i]);
        }
    }
    while(woend.back() == ee2) woend.pop_back();
    if(good1(wobegin, wobegin.size()) || good1(woend, woend.size())) return true;
    //split it up
    if(!repped){
        for(int x=2; x<n;x++){
            // split into n/x groups of x
            if(n%x!=0) continue;
            vector<int> t;
            for(int i=0;i<x;i++) t.push_back(v[i]);
            bool ok =true;
            for(int i=0;i<x;i++){
                int val = t[i];
                for(int k=0;k<(n/x);k++){
                    if(v[i+k*x]!=val) { ok=false; break; } 
                }
            }
            if(ok) if(good2(t, t.size(), true)) return true;
        }
    }
    return false;
}
bool good3(vector<int> v, int n, bool repped=false){
    vector<int> wobegin, woend=v;
    int ee1=v[0], ee2 = v[n-1];
    for(int i=1;i<n;i++){
        if(v[i]!=ee1){
            ee1=-1;
            wobegin.push_back(v[i]);
        }
    }
    while(woend.back() == ee2) { woend.pop_back(); if(good2(woend,woend.size())){ return true; }}
    if(good2(wobegin, wobegin.size()) || good2(woend, woend.size())) return true;
    while(wobegin.size()<n-1) {wobegin.insert(wobegin.begin(), v[0]); if(good2(wobegin, wobegin.size())){ return true; }}
    //split it up
    if(!repped){
        for(int x=2; x<n;x++){
            if(n%x!=0) continue;
            vector<int> t;
            for(int i=0;i<x;i++) t.push_back(v[i]);
            bool ok =true;
            for(int i=0;i<x;i++){
                int val = t[i];
                for(int k=0;k<(n/x);k++){
                    if(v[i+k*x]!=val) { ok=false; break; } 
                }
            }
            if(ok) if(good3(t, t.size(), true)) return true;
        }
    }
    return false;
}

void solve(){
    int n,k;cin>>n>>k;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    if(k==1){
        if(good1(v,n))cout<<"YES\n";
        else cout<<"NO\n";
    }
    else if(k==2){
        if(good1(v,n) || good2(v,n))cout<<"YES\n";
        else cout<<"NO\n";
    }
    else{
        if(good1(v,n) || good2(v,n) || good3(v,n))cout<<"YES\n";
        else cout<<"NO\n";
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    while(t--)solve();
}