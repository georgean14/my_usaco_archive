#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

struct Moves{
    int minEven, maxEven, minOdd, maxOdd;
};

void solve(){
    int n,m,k;
    cin>>n>>m>>k;
    vector<Moves> v; // even odd
    for(int i=0;i<m;i++){
        int maxOdd=0, maxEven=0, minOdd=INT32_MAX, minEven=INT32_MAX;
        for(int i=0;i<k;i++){
            int x; cin>>x;
            if(x%2==0) maxEven = max(maxEven, x);
            if(x%2==1) maxOdd = max(maxOdd, x);
            if(x%2==0) minEven = min(minEven, x);
            if(x%2==1) minOdd = min(minOdd, x);
        }
        v.push_back({minEven, maxEven,minOdd,maxOdd});
    }
    vector<int> bestCase(v.size());
    vector<int> minPoint(v.size()+1,0); // inclusive
    vector<pair<int,int>> a(v.size()); // first is even, second is odd 
    for(int i=0;i<m;i++){
        int chooseEven = -v[i].maxOdd;
        int chooseOdd = -v[i].maxEven;
        if(chooseEven == 0){
            chooseEven = v[i].minEven;
        }
        if(chooseOdd == 0){
            chooseOdd = v[i].minOdd;
        }
        a[i] = mp(chooseEven, chooseOdd);
        int val = max(chooseEven, chooseOdd);
        if(i==0){
            bestCase[i] = val;
        }else{
            bestCase[i] = val+bestCase[i-1];
        }
    }
    int curmin = INT32_MAX;
    for(int i=m-1;i>=0;i--){
        curmin = min(curmin, bestCase[i]);
        minPoint[i] = curmin;
    }
    // for(int i=0;i<bestCase.size();i++) printf("bestCase[%d] = %d\n", i, bestCase[i]);
    vector<string> ans; // 0 is even, 1 is odd
    for(int i=0;i<m;i++){
        int chooseEven = a[i].first;
        int chooseOdd = a[i].second;
        // printf("i=%d, n=%d, choose even: %d, choose odd: %d\n", i,n,chooseEven, chooseOdd);
        if(chooseEven>=chooseOdd){
            ans.push_back("Even");
            n+=chooseEven;
        }else{
            if (n+chooseEven+(minPoint[i+1] - bestCase[i])>0 && n+chooseEven>0) {
                ans.push_back("Even");
                n+=chooseEven;
            } else{
                ans.push_back("Odd");
                n+=chooseOdd;
            }
        }
        if(n<=0) {
            cout<<"-1\n";
            return;
        }
    }
    for(int i=0;i<ans.size();i++){
        if(i==ans.size()-1){
            cout<<ans[i]<<'\n';
        }else{
            cout<<ans[i]<<" ";
        }
    }
}

int main(){
	// ios_base::sync_with_stdio(false);
    // cin.tie(0);
    int t; cin>>t;
    for(int i=0;i<t;i++) { solve(); }
}
/*
1
4243 16 2
339 900
640 931
343 492
179 748
379 228
389 100
567 736
475 96
854 185
234 815
249 860
739 186
68 433
828 989
377 777
748 224
*/