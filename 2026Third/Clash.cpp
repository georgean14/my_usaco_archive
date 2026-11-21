#include<bits/stdc++.h>
using namespace std;
using ll = long long;
vector<int> v;
int bsearch(vector<pair<int,ll>>& cycles, ll t){
    int ans=-1, l=0, r=cycles.size()-1;
    while(l<=r){
        int mid=l+(r-l)/2;
        if(t<cycles[mid].second) r=mid-1;
        else{ ans=mid; l=mid+1; }
    }
    return ans;
}
int main(){
    int n,h,k; cin>>n>>h;
    v.resize(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<bool> wincon(n,false); cin>>k;
    for(int i=0;i<k;i++){ int x; cin>>x; wincon[x-1]=true; }
    vector<pair<int,ll>> cycle;
    vector<int> csum;
    queue<int> q;
    for(int i=h;i<n;i++) q.push(i);
    auto cmp =[](int a, int b){ return v[b]<v[a]; };
    priority_queue<int, vector<int>, decltype(cmp)> pqwin(cmp);
    priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
    for(int i=0;i<h;i++){
        if(wincon[i]) pqwin.push(i);
        else pq.push(i);
    }
    ll time=0;
    while(cycle.size()!=(n-h+1)){
        if(!pqwin.empty()){
            time+=v[pqwin.top()];
            cycle.push_back({pqwin.top(), time});
            if(csum.size()==0)csum.push_back(wincon[pqwin.top()]);
            else csum.push_back(csum.back()+wincon[pqwin.top()]);
            pqwin.pop();
        }else{
            time+=v[pq.top()];
            cycle.push_back({pq.top(), time});
            if(csum.size()==0)csum.push_back(wincon[pq.top()]);
            else csum.push_back(csum.back()+wincon[pq.top()]);
            pq.pop();
        }
        int i=q.front();q.pop();
        if(wincon[i]) pqwin.push(i);
        else pq.push(i);
    }
    int qq; cin>>qq;
    for(int query=1;query<=qq;query++){
        ll t; cin>>t;
        ll ans = (t/cycle.back().second)*csum.back();
        int idx=bsearch(cycle, t%cycle.back().second);
        if(idx!=-1) ans+=csum[idx];
        cout<<ans<<'\n';
    }
}