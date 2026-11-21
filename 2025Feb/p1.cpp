#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void doStuff(vector<int>& a, int n){
    vector<int> b;
    set<int> usedI;
    int prev = -1;
    for(int i=n-1;i>=0;i--){
        if(a[i]>=prev){
            b.push_back(a[i]);
            prev=a[i];
            usedI.insert(i);
        }
    }
    reverse(b.begin(), b.end());
    if(b.size()==a.size()){
        for(int i=0;i<b.size();i++){
            if(i==b.size()-1) cout<<b[i]<<"\n";
            else cout<<b[i]<<" ";
        }
        return;
    }
    int priorityIdx;
    int best=0;
    for(int i=0;i<a.size();i++){
        if(usedI.find(i)==usedI.end()){
            if(a[i]>=best){
                best=a[i];
                priorityIdx = i;
            }
        }
    }
    auto upperIdx = usedI.upper_bound(priorityIdx);
    int val = a[*upperIdx];
    if(upperIdx == usedI.begin()){
        // move upperIdx to the very beginning
        a.erase(a.begin()+*upperIdx);
        a.insert(a.begin(), val);
    }else{
        auto toIdxIt = upperIdx;
        toIdxIt--;
        int toIdx = *toIdxIt+1;
        a.erase(a.begin()+*upperIdx);
        a.insert(a.begin()+toIdx, val);
    }
    b.clear();
    prev=-1;
    for(int i=n-1;i>=0;i--){
        if(a[i]>=prev){
            b.push_back(a[i]);
            prev=a[i];
            usedI.insert(i);
        }
    }
    reverse(b.begin(),b.end());
    for(int i=0;i<b.size();i++){
        if(i==b.size()-1) cout<<b[i]<<"\n";
        else cout<<b[i]<<" ";
    }
}

void solve(){
    int n; cin>>n;
    vector<int> _a(n);
    for(int i=0;i<n;i++)cin>>_a[i];
    vector<int> b;
    int prev = -1;
    int highestPillar=-1, secondHighestPillar=-1;
    vector<int> a;
    for(int i=n-1;i>=0;i--){
        // printf("i=%d, highest = %d, secondHighest = %d\n", i,highestPillar, secondHighestPillar);
        if(_a[i]>=secondHighestPillar)a.push_back(_a[i]);
        if(_a[i]>=prev){
            b.push_back(_a[i]);
            prev=_a[i];
        }
        if(_a[i]>highestPillar){
            if(highestPillar==-1) highestPillar=_a[i];
            else{
                secondHighestPillar=highestPillar;
                highestPillar=_a[i];
            }
        }else if(_a[i]>secondHighestPillar){ //second highest < a[i] <= highest
            secondHighestPillar=_a[i];
        }
    }
    reverse(b.begin(),b.end());
    reverse(a.begin(),a.end());
    // for(auto e :a) cout<<e<<" ";
    doStuff(a,a.size());
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    while(t--) solve();
}