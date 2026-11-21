#include<bits/stdc++.h>
using namespace std;
vector<int> maxeq(vector<int>& x, int n){
    map<int,int> _xcnt;
    for(int i=0;i<n;i++) _xcnt[x[i]]++;
    vector<pair<int,int>> xcnt;
    for(auto e: _xcnt) xcnt.push_back({e.first, e.second});
    vector<int> pairs(xcnt.size(),0);
    int eq=0,dif1=0, carry=0;
    for(int i=0;i<xcnt.size();i++){
        if(carry!=0 && (xcnt[i].first-xcnt[i-1].first>1)){return{-1};}
        xcnt[i].second-=carry;
        dif1+=carry;
        eq+=(xcnt[i].second/2);
        pairs[i]+=xcnt[i].second/2;
        if(xcnt[i].second%2==0) carry=0;
        else carry=1;
    }
    if(carry!=0){return {-1};}
    int better=0;
    for(int i=1;i<xcnt.size();i++){
        if(xcnt[i].first-xcnt[i-1].first==1){
            better+=2*min(pairs[i], pairs[i-1]);
            pairs[i]-=min(pairs[i], pairs[i-1]);
            pairs[i-1]-=min(pairs[i], pairs[i-1]);
        } 
    }
    return {eq, dif1, eq-better, dif1+better};
}

void solve(){
    int n; cin>>n;
    vector<int> x(n), y(n);
    for(int i=0;i<n;i++) cin>>x[i]>>y[i];
    sort(x.begin(),x.end());
    sort(y.begin(),y.end());
    vector<int> maxeqx = maxeq(x, n);
    vector<int> maxeqy = maxeq(y, n);
    if(maxeqx[0]==-1 || maxeqy[0]==-1){cout<<"NO\n"; return;}
    set<pair<int,int>> yval;
    int aa = maxeqy[0], bb=maxeqy[1];
    while(bb<=maxeqy[3]){
        yval.insert({bb,aa});
        bb+=2;aa-=2;
    }   
    aa=maxeqx[0], bb=maxeqx[1];
    while(bb<=maxeqx[3]){
        if(yval.find({aa,bb})!=yval.end()){ cout<<"YES\n"; return; }
        bb+=2;aa-=2;
    }
    cout<<"NO\n";
}

int main(){
    int t; cin>>t;
    while(t--)solve();
}