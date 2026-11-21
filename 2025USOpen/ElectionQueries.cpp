#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    int n,q; cin>>n>>q;
    vector<int> votes(n,0), v(n);
    for(int i=0;i<n;i++) { cin>>v[i]; v[i]--; votes[v[i]]++; }
    map<int,set<int>> cnt;
    for(int i=0;i<n;i++) if(votes[i]!=0) cnt[votes[i]].insert(i);
    for(int qq=0;qq<q;qq++){
        int i, x; cin>>i>>x; i--; x--;
        cnt[votes[v[i]]].erase(v[i]); if(cnt[votes[v[i]]].size()==0) cnt.erase(votes[v[i]]); votes[v[i]]--; if(votes[v[i]]!=0) cnt[votes[v[i]]].insert(v[i]);
        v[i]=x;
        cnt[votes[v[i]]].erase(v[i]); if(cnt[votes[v[i]]].size()==0) cnt.erase(votes[v[i]]); votes[v[i]]++; cnt[votes[v[i]]].insert(v[i]);
        auto it_backwards = cnt.end(), it = cnt.begin(); it_backwards--;
        int ans=0;
        int l=1e9, r=-1;
        while(it!=cnt.end()){
            while((it_backwards->first>=(cnt.rbegin()->first-it->first))){
                l=min(l, *it_backwards->second.begin());
                r=max(r, *it_backwards->second.rbegin());
                if(it_backwards==cnt.begin()) break;
                it_backwards--;
            }
            ans=max(ans, *it->second.rbegin()-l);
            ans=max(ans, r-*it->second.begin());
            it++;
        }
        cout<<ans<<'\n';
    }
}