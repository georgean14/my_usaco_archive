#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

ll doStuff(ll slope, vector<pair<ll,ll>>& far_negativeSlope, unordered_set<int>& used){
    ll miny=INT64_MAX;
    int idx=0;
    for(int i=0;i<far_negativeSlope.size();i++){
        if(used.find(i)!=used.end()) continue;
        ll cury = far_negativeSlope[i].second- slope * far_negativeSlope[i].first;
        if(cury<miny) {
            idx = i;
            miny = cury;
        }
    }
    used.insert(idx);
    return miny;
}
ll doStuff2(ll slope, vector<pair<ll,ll>>& far_positiveSlope, unordered_set<int>& used){
    ll maxy=INT64_MIN;
    int idx=0;
    for(int i=0;i<far_positiveSlope.size();i++){
        if(used.find(i)!=used.end()) continue;
        ll cury = far_positiveSlope[i].second- slope * far_positiveSlope[i].first;
        if(cury>maxy) {
            idx = i;
            maxy = cury;
        }
    }
    used.insert(idx);
    return maxy;
}

void dlkfjslkjfje_flwekj(){
    int n;
    ll x1;
    cin>>n>>x1;
    vector<ll> close; // coordinate is (x1, close[i])
    vector<pair<ll,ll>> far_negativeSlope;
    vector<pair<ll,ll>> far_positiveSlope;
    for(int i=0;i<n;i++){
        ll y1,y2,x2;
        cin>>y1>>y2>>x2;
        close.push_back(y1);
        close.push_back(y2);
        far_negativeSlope.push_back(mp(x2,y2));
        far_positiveSlope.push_back(mp(x2,y1));
    }
    vector<ll> positiveSlopes;
    vector<ll> negativeSlopes;
    vector<ll> positiveSlopesAfter;
    vector<ll> negativeSlopesAfter;
    for(int i=0;i<4*n;i++){
        ll x; cin>>x;
        if(x<0) negativeSlopes.push_back(x);
        else positiveSlopes.push_back(x);
    }
    sort(close.begin(), close.end());
    sort(positiveSlopes.begin(), positiveSlopes.end());
    sort(negativeSlopes.begin(), negativeSlopes.end(), greater<int>());
    if(far_negativeSlope.size()>negativeSlopes.size() || far_positiveSlope.size()>positiveSlopes.size()){
        cout<<"-1\n";
        return;
    }
    for(int i=0;i<negativeSlopes.size();i++){
        if(i>=far_negativeSlope.size()) negativeSlopesAfter.push_back(negativeSlopes[i]);
    }
    for(int i=0;i<positiveSlopes.size();i++){
        if(i>=far_positiveSlope.size()) positiveSlopesAfter.push_back(positiveSlopes[i]);
    }
    for(int i=0;i<negativeSlopesAfter.size();i++) negativeSlopes.pop_back();
    for(int i=0;i<positiveSlopesAfter.size();i++) positiveSlopes.pop_back();

    // cout<<"far_negativeSlope: ";
    // for(auto e: far_negativeSlope){
    //     cout << "(" << e.first << ", " << e.second << ") "<<endl;;
    // }
    // cout<<endl;

    // cout<<"far_positiveSlope: ";
    // for(auto e: far_positiveSlope){
    //     cout << "(" << e.first << ", " << e.second << ") "<<endl;;
    // }
    // cout<<endl;

    // cout<<"close points: ";
    // for(auto e: close){
    //     printf("(%lld, %lld) ", x1, e);
    // }
    // cout<<endl;

    // cout<<"negativeSlopes used in far points: ";
    // for(auto e: negativeSlopes) cout<<e<<" ";
    // cout<<endl;

    // cout<<"negativeSlopes used in close points: ";
    // for(auto e: negativeSlopesAfter) cout<<e<<" ";
    // cout<<endl;


    // cout<<"positiveSlopes used in far points: ";
    // for(auto e: positiveSlopes) cout<<e<<" ";
    // cout<<endl;

    // cout<<"poisitiveSlopes used in close points: ";
    // for(auto e: positiveSlopesAfter) cout<<e<<" ";
    // cout<<endl;

    ll maxy=INT64_MIN;

    sort(negativeSlopes.begin(), negativeSlopes.end());
    sort(negativeSlopesAfter.begin(), negativeSlopesAfter.end());
    unordered_set<int> used;
    for(int i=0;i<negativeSlopes.size();i++){
        ll slope = negativeSlopes[i];
        maxy = max(maxy, doStuff(slope, far_negativeSlope, used));
    }

    for(int i=0;i<negativeSlopesAfter.size();i++){
        ll slope = negativeSlopesAfter[i];
        maxy = max(maxy, close[i]-slope*x1);
    }

    ll miny=INT64_MAX;

    sort(positiveSlopes.begin(), positiveSlopes.end(), greater<int>());
    sort(positiveSlopesAfter.begin(), positiveSlopesAfter.end(), greater<int>());
    used.clear();
    for(int i=0;i<positiveSlopes.size();i++){
        ll slope = positiveSlopes[i];
        miny = min(miny, doStuff2(slope, far_positiveSlope, used));
    }

    for(int i=0;i<positiveSlopesAfter.size();i++){
        ll slope = positiveSlopesAfter[i];
        miny = min(miny, close[close.size()-1-i]-slope*x1);
    }
    cout<<maxy - miny<<'\n';

}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    for(int i=0;i<t;i++) dlkfjslkjfje_flwekj();
}