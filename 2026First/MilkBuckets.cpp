#include <bits/stdc++.h>
using namespace std;
using ll = long long;
class SegTree{ // 0-indexed
private:
    vector<int> st,v;
    void recalculate(int idx){ st[idx]=(st[2*idx+1]+st[2*idx+2]); }
    void build(int node, int left, int right){
        if(left==right) st[node]=v[left];
        else{
            int mid=left+(right-left)/2;
            build(2*node+1, left,mid);
            build(2*node+2, mid+1,right);
            recalculate(node);
        }
    }
    void update(int node, int left, int right, int x, int y) {
        if(left==right) st[node]=y;
        else{
            int mid = left+(right-left)/2;
            if(x<=mid) update(2*node+1, left, mid, x,y);
            else update(2*node+2, mid+1, right, x,y);
            recalculate(node);
        }
    }
    int query(int node, int left, int right, int x, int y){
        if(x<=left && y>=right){
            return st[node];
        }
        else{
            int answer=0, mid = left+(right-left)/2;
            if(x<=mid) answer=answer+query(2*node+1,left, mid, x,y);
            if(y>=mid+1) answer=answer+query(2*node+2,mid+1, right, x,y);
            return answer;
        }
    }

public: 
    SegTree(vector<int>& vec):v(vec),st(4*vec.size(),0) {build(0,0,vec.size()-1);}
    void update(int x, int y) {update(0,0,v.size()-1,x,y);}
    int query(int x, int y) { return query(0,0,v.size()-1,x,y);}
};
 
void solve(){
    int n; cin>>n;
    vector<int> v(n), vec(n,0);
    for(int i=0;i<n;i++)cin>>v[i];
    map<int,vector<int>> m; 
    for(int i=0;i<n;i++) m[v[i]].push_back(i);
    SegTree st(vec);
    ll ans=0;
    for(auto e: m){
        ll tans=1e18;
        vector<ll> t1,t2;
        for(int i=0;i<e.second.size();i++){
            if(t1.size()!=0) t1.push_back(t1.back() + st.query(0, e.second[i]));
            else t1.push_back(st.query(0, e.second[i]));
        }
        for(int i=e.second.size()-1;i>=0;i--){
            if(t2.size()!=0) t2.push_back(t2.back() + st.query(e.second[i], n-1));
            else t2.push_back(st.query(e.second[i], n-1));
        }
        reverse(t2.begin(),t2.end());
        for(int i=0;i<e.second.size();i++) st.update(e.second[i], 1);
        for(int i=0;i<e.second.size();i++){
            if(i>0) tans=min(tans, t1[i-1]+t2[i]);
            else tans=min(tans, t2[i]);
        }
        tans=min(t1[e.second.size()-1], tans);

        ans+=tans;
    }
    cout<<ans<<'\n';
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}