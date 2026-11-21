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

struct Cow{
    ll pos;
    int weight, dir;
};

bool sortPos(Cow a, Cow b){
    return a.pos < b.pos;
}

int main(){
    setIO("meetings");
    int n; ll l;
    cin>>n>>l;
    int total_weight=0;
    set<ll> backward_cows;
    vector<Cow> v;
    for(int i=0;i<n;i++){
        ll pos; int weight,dir;
        cin>>weight>>pos>>dir;
        v.push_back({pos,weight,dir});
        total_weight+=weight;
        if(dir==-1) {
            backward_cows.insert(pos);
        }
    }
    sort(v.begin(),v.end(), sortPos);
    vector<pair<ll,int>> endpt; // pair<when the cow stops, weight of cow>
    for(int i=0;i<n;i++){
        if(v[i].dir==1){
            endpt.push_back(mp(l-v[i].pos, v[i].weight));
        }else{
            endpt.push_back(mp(v[i].pos, v[i].weight));
        }
    }
    sort(endpt.begin(), endpt.end());
    int cur_weight=0;
    ll T;
    for(int i=0;i<endpt.size();i++){
        if(cur_weight>total_weight/2){
            break;
        }
        cur_weight+=endpt[i].second;
        T=endpt[i].first;
    }
    int ans=0;
    for(int i=0;i<n;i++){
        if(v[i].dir==-1){
            //backward facing cow
            backward_cows.erase(i);
        }
        else{
            for(auto e: backward_cows){
                if((float)(e-v[i].dir)/2 > (float)T){
                    break;
                }
                ans++;
            }
        }
    }
    cout<<ans;
    
}