#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n,m;
    vector<pair<ll,ll>> intervals;
    vector<ll> starts, ending;
    cin>>n>>m;
    intervals.resize(n);
    starts.resize(2*m+2,0);
    ending.resize(2*m+2,0);
    for(int i=0;i<n;i++) cin>>intervals[i].first>>intervals[i].second;
    vector<ll> aFreq, bFreq;
    aFreq.resize(m+1,0);
    bFreq.resize(m+1,0);
    for(int i=0;i<n;i++){
        aFreq[intervals[i].first]++;
        bFreq[intervals[i].second]++;
    }
    for(int i=0;i<=m;i++){
        for(int j=0;j<=m;j++){
            starts[i+j] += (ll)aFreq[i]*aFreq[j];
            ending[i+j] += (ll)bFreq[i]*bFreq[j];
        }
    }
    ll cur=0;
    for(int i=0;i<=2*m;i++){
        cur+=starts[i];
        cout<<cur<<"\n";
        cur-=ending[i];
    }

}