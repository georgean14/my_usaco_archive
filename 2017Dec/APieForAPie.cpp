#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct e{  pair<int,int> p; int index; bool t; int c; };
int main(){
    freopen("piepie.in","r", stdin);
    freopen("piepie.out", "w", stdout);
    int n,d; cin>>n>>d;
    multiset<pair<pair<int,int>,int>> elsie, bessie;
    vector<int> ans(n,-1);
    queue<e> q; // 0 for Bessie, 1 for Elsie
    for(int i=0;i<n;i++){
        int a, b; cin>>a>>b;
        if(b!=0) bessie.insert({{b,a},i});
        else { q.push({{b,a}, i,0,1}); ans[i]=1; }
    }
    for(int i=0;i<n;i++){
        int a, b; cin>>a>>b;
        if(a!=0) elsie.insert({{a,b},i});
        else q.push({{a,b},i, 1,1});
    }
    while(!q.empty()){
        bool cowType = q.front().t;
        pair<int,int> x = q.front().p;
        int curC = q.front().c;
        int curIndex = q.front().index;
        q.pop();
        if(cowType){//elsie
            int val = x.second;
            auto it = bessie.lower_bound({{val-d,-1},-1});
            vector<pair<pair<int,int>,int>> t;
            while(it!=bessie.end() && it->first.first<=val){ t.push_back(*it); it++; }
            for(auto e: t){
                q.push({e.first,e.second,0, curC+1});
                bessie.erase(e);
            }
        }else{ // bessie
            ans[curIndex]  = curC;
            int val = x.second;
            auto it = elsie.lower_bound({{val-d,-1},-1});
            vector<pair<pair<int,int>,int>> t;
            while(it!=elsie.end() && it->first.first<=val){ t.push_back(*it); it++; }
            for(auto e: t){
                q.push({e.first,e.second, 1,curC+1});
                elsie.erase(e);
            }
        }
    }
    for(auto e: ans)cout<<e<<'\n';
}