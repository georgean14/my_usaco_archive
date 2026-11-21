//Completed 5/10 test cases. Last 5 time out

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

int n,m,k;

void reverseVec(vector<int>& v, int i,int j){
    reverse(v.begin()+i, v.begin()+j+1);
}

int main(){
    setIO("swap");
    cin>>n>>m>>k;
    vector<int> first,a;
    for(int i=1;i<=n;i++){
        first.push_back(i);
    }
    a=first;
    vector<pair<int,int>> swaps;
    for(int i=0;i<m;i++){
        int x,y; cin>>x>>y;
        x--;y--;
        swaps.push_back(mp(x,y));
    }
    int cycleAmt=0;
    bool cycled=false;
    while(cycleAmt<k){
        for(int i=0;i<m;i++) reverseVec(a, swaps[i].first, swaps[i].second);
        cycleAmt++;
        if(a==first){
            cycled=true;
            break;
        }
    }
    if(!cycled){
        for(auto e: a) cout<<e<<'\n';
        return 0;
    }
    k=k%cycleAmt;
    cycleAmt=0;
    while(cycleAmt<k){
        for(int i=0;i<m;i++) reverseVec(a, swaps[i].first, swaps[i].second);
        cycleAmt++;
    }

    for(auto e: a) cout<<e<<'\n';
    return 0;

}