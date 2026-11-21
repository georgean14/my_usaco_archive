#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

map<int,int> m;
int doStuff(vector<int>& a, vector<int>& b){
    // compare b to a
    map<int,int> m2;
    for(int i=0;i<b.size();i++) m2[b[i]]=i;
    map<int,int> ans;
    for(int i=0;i<a.size();i++){
        if(m2.find(a[i])==m2.end()) continue;
        int j = m2[a[i]];
        if(j<i){
            j+=a.size();
        }
        if(ans.find(j-i) != ans.end()) ans[j-i]++;
        else ans[j-i]=1;
    }
    int returnAns=ans.begin()->second;
    for(auto e: ans){
        returnAns = max(returnAns, e.second);
    }
    return returnAns;
}

int main(){
	// ios_base::sync_with_stdio(false);
    // cin.tie(0);
    int n,k;
    cin>>n>>k;

    vector<int> v, input;
    unordered_set<int> untouched;
    for(int i=1;i<=n;i++) {
        untouched.insert(i);
    }

    for(int i=0;i<k;i++){
        int x; cin>>x;
        v.push_back(x);
        untouched.erase(x);
        m[x]=i;
    }
    for(int i=0;i<k;i++){
        int x; cin>>x;
        input.push_back(x);
        untouched.erase(x);
    }

    int ans1 = doStuff(v, input);
    reverse(input.begin(), input.end());
    // cout<<"------------------\n";
    int ans2 = doStuff(v, input);

    // printf("ans1=%d, ans2=%d, untouched: %d\n", ans1, ans2, (int)untouched.size());

    cout<<max(ans1,ans2) + untouched.size();

}