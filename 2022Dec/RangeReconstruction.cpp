#include <bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

int main(){
   int n;
   cin>>n;
   vector<vector<ll>> v;
   v.resize(n);
   for(int i=0;i<n;i++){
       for(int j=i;j<n;j++){
           ll x; cin>>x;
           v[j].push_back(x);
       }
   }
   vector<ll> ans;
   vector<pair<ll,ll>> range;
   ans.resize(n);
   ans[0] = 0;
   range.resize(n);
   range[0] = mp(0,0);
   for(int i=1;i<n;i++){
       bool ok = false;
       ll a,b;
       for(int j=0;j<v[i].size()-1;j++){
           if(v[i-1][j]!=v[i][j]){
               a = range[j].first + v[i][j];
               b = range[j].second - v[i][j];
               ok=true;
               break;
           }
       }
       if(!ok){
           // every range is the same range as before
           ans[i] = ans[i-1];
           range[i] = mp(ans[i], ans[i]);
           continue;
       }
       bool aok=true, bok=true;
       for(int j=0;j<v[i].size()-1;j++){
           ll upper = max(range[j].second, a);
           if(upper - range[j].first != v[i][j]) aok = false;
           ll lower = min(range[j].first, b);
           if(range[j].second - lower != v[i][j]) bok = false;
       }
       if(aok){
           ans[i]=a;
           range[i]=mp(ans[i], ans[i]);
           for(int j=0;j<v[i].size()-1;j++){
               ll upper = max(range[j].second, a);
               range[j] = mp(range[j].first, upper);
           }
       }else if(bok){
           ans[i]=b;
           range[i]=mp(ans[i], ans[i]);
           for(int j=0;j<v[i].size()-1;j++){
               ll lower = min(range[j].first, b);
               range[j] = mp(lower, range[j].second);
           }
       }
   }
   for(int i=0;i<ans.size();i++){
       if(i==ans.size()-1) cout<<ans[i];
       else cout<<ans[i]<<" ";
   }
}



