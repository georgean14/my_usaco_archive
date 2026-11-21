#include <bits/stdc++.h>
using namespace std;

vector<int> st,vi, v;
void recalculate(int idx){
    st[idx]=(st[2*idx+1]+st[2*idx+2]);
}

void build(int node, int left, int right){
    if(left==right){
        st[node]=v[left];
    }else{
        int mid=left+(right-left)/2;
        build(2*node+1, left,mid);
        build(2*node+2, mid+1,right);
        recalculate(node);
    }
}

void update(int node, int left, int right, int x, int y) {
    if(left==right){
        st[node]=y;
    }else{
        int mid = left+(right-left)/2;
        if(x<=mid){
            update(2*node+1, left, mid, x,y);
        }else{
            update(2*node+2, mid+1, right, x,y);
        }
        recalculate(node);
    }
}

int query(int node, int left, int right, int x, int y){
    if(x<=left && y>=right){
        return st[node];
    }
    else{
        int answer=0;
        int mid = left+(right-left)/2;
        if(x<=mid){
            answer=answer+query(2*node+1,left, mid, x,y);
        }if(y>=mid+1){
            answer=answer+query(2*node+2,mid+1, right, x,y);
        }
        return answer;
    }
}

int main() {
    freopen("haircut.in", "r", stdin);
    freopen("haircut.out", "w", stdout);
    int n; cin>>n;
    vi.resize(n);
    for(int i=0;i<n;i++)cin>>vi[i];
    v.resize(n,1);
    st.resize(4*n+5);
    build(0, 0, n-1);

    map<int, vector<int>> m; 
    for(int i=0;i<n;i++) m[vi[i]].push_back(i);
    long long ans=0;
    for(int i=0;i<n;i++){
        if(m.find(i-1)==m.end()){cout<<ans<<'\n'; continue;}
        for(auto e: m[i-1]){
            update(0, 0, n-1, e, 0);
            ans+=(long long)query(0, 0, n-1, 0, e);
        }
        cout<<ans<<'\n';
    }
}