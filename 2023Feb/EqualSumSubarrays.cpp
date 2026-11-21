#include<bits/stdc++.h>
using namespace std;
using ll=long long;
struct interval{ ll s; int l,r; };
bool csort(interval a, interval b){ return a.s<b.s; }
int main(){
    int n; cin>>n;
    vector<ll> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<vector<ll>>sums(n, vector<ll>(n,INT64_MAX));
    vector<interval>intervals; 
    for(int i=0;i<n;i++){
        sums[i][i]=v[i];
        intervals.push_back({sums[i][i],i,i});
        for(int j=i+1;j<n;j++){
            sums[i][j]=sums[i][j-1]+v[j];
            intervals.push_back({sums[i][j],i,j});
        }
    }
    sort(intervals.begin(),intervals.end(), csort);
    for(int i=0;i<n;i++){
        ll ans=INT64_MAX;
        for(int j=0;j<intervals.size()-1;j++){
            if((intervals[j].l<=i)&&(i<=intervals[j].r)&&((intervals[j+1].l>i)||(i>intervals[j+1].r)))ans=min(ans, intervals[j+1].s-intervals[j].s);
            if((intervals[j+1].l<=i)&&(i<=intervals[j+1].r)&&((intervals[j].l>i)||(i>intervals[j].r)))ans=min(ans, intervals[j+1].s-intervals[j].s);
        }
        cout<<ans<<'\n';
    }

}