#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

int k,m,n;
set<ll> ops;
vector<pair<ll,ll>> grass; //pair<pos, tastiness>
vector<int> upTracker;
vector<ll> tastiness_psum;

pair<ll,ll> dist(int i){ 
    auto up_it = ops.upper_bound(grass[i].first);
    if(up_it==ops.begin()){
        //nothing less than i
        return mp(-1, *up_it);
    }
    if(up_it==ops.end()){
        up_it--;
        return mp(*up_it, 1000000005);
    }
    auto down_it = up_it;
    down_it--;
    ll dist = min(*up_it - grass[i].first, grass[i].first - *down_it);
    return mp(grass[i].first-dist,grass[i].first+dist);
}

int main(){
    setIO();
    cin>>k>>m>>n;
    tastiness_psum.resize(k+1,0);
    upTracker.resize(k);
    for(int i=0;i<k;i++){
        ll a,b;cin>>a>>b;
        grass.push_back(mp(a,b));
    }
    sort(grass.begin(), grass.end());

    for(int i=1;i<k+1;i++){
        tastiness_psum[i]=tastiness_psum[i-1] + grass[i-1].second;
    }
    for(int i=0;i<m;i++){
        ll x; cin>>x;
        ops.insert(x);
    }
    int prevCeil = grass.size()-1;
    upTracker[k-1] = prevCeil;
    for(int i=grass.size()-2;i>=0;i--){
        if(ops.upper_bound(grass[i].first)!=ops.upper_bound(grass[i+1].first)) {
            prevCeil = i;
        }
        upTracker[i]=prevCeil;
    }

    vector<ll> end_ans(2,0);
    int starti, endi;
    for(int i=0;i<k;i++){
        if(grass[i].first>*ops.begin()) { starti = i; break; }
        end_ans[0]+=grass[i].second;
    }
    for(int i=k-1;i>=0;i--){
        if(grass[i].first<*ops.rbegin()) { endi = i; break; }
        end_ans[1]+=grass[i].second;
    }

    int i=starti;
    int j=starti;
    int prevBoundStart=upTracker[0]+1, prevBoundEnd=upTracker[starti];
    ll curSum=grass[starti].second;
    ll maxSum=0;
    while(i<=endi && j<=endi){
        // printf("i=%d, j=%d\n",i,j);
        pair<ll,ll> i_bound = dist(i);
        pair<ll,ll> j_bound = dist(j);
        if(i_bound.second>j_bound.first){ // good
            maxSum=max(curSum, maxSum);
            ll taste = tastiness_psum[prevBoundEnd+1]-tastiness_psum[prevBoundStart];
            // printf("taste = %lld, prevBoundStart = %d, prevBoundEnd = %d, %lld\n", taste, prevBoundStart, prevBoundEnd,(tastiness_psum[j+1]-tastiness_psum[i]));
            j++;
            if(ops.upper_bound(grass[i].first)!=ops.upper_bound(grass[j].first)){
                // printf("adding, pushing back %lld and %lld\n", maxSum, taste-maxSum);
                end_ans.push_back(maxSum);
                end_ans.push_back(taste - maxSum);
                prevBoundStart = j;
                prevBoundEnd=upTracker[j];
                maxSum=0;
            }
            curSum+=grass[j].second;
        }else {
            curSum-=grass[i].second;
            i++;
        }
    }

    sort(end_ans.begin(), end_ans.end(), greater<ll>());

    ll final_ans=0;

    for(int i=0;i<n;i++) final_ans+=end_ans[i];

    cout<<final_ans;

}