#include<bits/stdc++.h>
using namespace std;
using ll=long long;
class BIT{
    private: vector<int> fenwickTree;
public:
    BIT(int n):fenwickTree(n+1){}
    void update(int i, int addAmt){
        if(i<=0)return;
        while(i<fenwickTree.size()){
            fenwickTree[i]+=addAmt;
            i+=(i&(-i));
        }
    }
    int queryn(int n){
        int ans=0;
        while(n>0){
            ans+=fenwickTree[n];
            n-=(n&(-n));
        }
        return ans;
    }
    int query(int l, int r){ return queryn(r)-queryn(l-1); }
};
    
int main(){
    int n; cin>>n;
    vector<int> b(n);for(int i=0;i<n;i++)cin>>b[i];
    vector<vector<int>> pos(n+1);
    for(int i=0;i<n;i++) pos[b[i]].push_back(i);
    vector<int> indices(n+1,0);
    BIT bit(n);
    ll ans=0;
    for(int i=0;i<n;i++){
        //ans += (  # of unique values between (pos[b[i]][indices[b[i]]-1], i) exlcusive ) or if indices[b[i]]==0 then [0, i) 
        if(indices[b[i]]==0){
            ans+=bit.query(1,i);
        }else{
            ans+=bit.query(pos[b[i]][indices[b[i]]-1]+2, i);
            bit.update(pos[b[i]][indices[b[i]]-1]+1,-1);
        }
        bit.update(i+1,1);
        indices[b[i]]++;
    }
    cout<<ans<<'\n';
}