#include<bits/stdc++.h>
using namespace std;
int eq=0;
int calc(vector<pair<int,int>> v, int n){
    int ans=0;
    for(int i=0;i<n;i++){
        set<int> yvals; yvals.insert(v[i].second);
        for(int j=i+1;j<n;j++){
            int len = v[j].first-v[i].first;
            yvals.insert(v[j].second);
            if(abs(v[j].second-v[i].second)>(len)) { continue; }
            auto it2 = yvals.find(max(v[j].second,v[i].second));
            auto it1 = yvals.lower_bound(max(v[j].second,v[i].second)-len);
            ans++;
            if((*it2-*it1)==len) eq++;
            while(true){
                if(next(it2)==yvals.end()){
                    if(*it1 == min(v[j].second, v[i].second)) break;
                    it1++; ans++;
                    if((*it2-*it1)==len) eq++;
                    continue;
                }
                auto it2_ = next(it2),it1_=next(it1);
                if((*it2_-1 - *it1)<len){
                    it2++;
                    ans++;
                    if((*it2-*it1)==len) eq++;
                }else if((*it2_-1 - *it1)>len){
                    if(*it1 == min(v[j].second, v[i].second)) break;
                    it1++;
                    ans++;
                    if((*it2-*it1)==len) eq++;
                }else{
                    if(*it1 == min(v[j].second, v[i].second)) break;
                    it1++; it2++;
                    ans++;
                    if((*it2-*it1)==len) eq++;
                }
            }
        }

    }
    return ans;
}
int main(){
    int n; cin>>n;
    vector<pair<int,int>> v(n);
    for(int i=0;i<n;i++)cin>>v[i].first>>v[i].second;
    int ans=n+1;
    sort(v.begin(),v.end());
    int x = calc(v,n);
    ans+=x;
    for(int i=0;i<n;i++)swap(v[i].first,v[i].second);
    sort(v.begin(),v.end());
    x = calc(v,n);
    ans+=x;
    ans-=(eq/2);
    cout<<ans<<'\n';
}