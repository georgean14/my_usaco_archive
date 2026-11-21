#include<bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> st,vi;

void recalc(int idx){
    st[idx]=st[2*idx+1]+st[2*idx+2];
}
void build(int idx, int left, int right){
    if(left==right) st[idx]=vi[left];
    else{
        int mid = left+(right-left)/2;
        build(2*idx+1, left, mid);
        build(2*idx+2, mid+1, right);
        recalc(idx);
    }
}
void update(int idx, int left, int right, int i, int newVal){
    if(left==right) st[idx]=newVal;
    else{
        int mid = left+(right-left)/2;
        if(i<=mid) update(2*idx+1, left, mid, i, newVal);
        else update(2*idx+2, mid+1, right, i, newVal);
        recalc(idx);    
    }
}
int query(int idx, int left, int right, int x, int y){
    if(x<=left && y>=right) return st[idx];
    else{
        int answer=0;
        int mid=left+(right-left)/2;
        if(x<=mid) answer+=query(2*idx+1, left, mid, x,y);
        if(y>=mid+1) answer+=query(2*idx+2, mid+1, right, x,y);
        return answer;
    }
}

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}
int main(){
    setIO("sleepy");
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];

    vi.resize(n,0);
    st.resize(4*n+5);

    int stopIdx=0;
    int lastElem=v[n-1];
    vi[v[n-1]-1]=1;
    for(int i=n-2;i>=0;i--){
        if(v[i]>lastElem){
            stopIdx=i+1;
            break;
        }
        lastElem=v[i];
        vi[v[i]-1]=1;
    }
    build(0, 0, n-1);
    vector<int> ans;
    for(int i=0;i<stopIdx;i++){
        ans.push_back(stopIdx-i-1+query(0, 0, n-1, 0, v[i]-1));
        update(0, 0, n-1, v[i]-1, 1);
    }

    cout<<ans.size()<<'\n';
    for(int i=0;i<ans.size()-1;i++)cout<<ans[i]<<" ";
    cout<<ans.back();
}