#include<bits/stdc++.h>
using namespace std;
using ll = long long;
struct e{ll pos; int w;};
int solve1(int n, int k, vector<e>& v){
    vector<pair<int,int>> intervals;
    int cur=0;
    for(int i=1;i<n;i++){
        if(v[i].pos-v[i-1].pos>k){
            intervals.push_back({cur, i-1});
            cur=i;
        }
    }
    intervals.push_back({cur, n-1});
    int ans=0;
    for(auto [start, end] : intervals){
        if((end-start+1)%2==0)continue;
        int tans=INT32_MAX;
        for(int i=start;i<=end;i++){
            if((i-start)%2==1) { if(v[i+1].pos-v[i-1].pos<=k)tans=min(tans, v[i].w); }
            else tans=min(tans, v[i].w);
        }
        ans+=tans;
    }
    return ans;
}
int solve2(int _n, int k, vector<e>& _v){
    vector<pair<int,int>> intervals;
    int cur=0;
    for(int i=1;i<=_n;i++){
        if(_v[i].pos-_v[i-1].pos>k){
            intervals.push_back({cur, i-1});
            cur=i;
        }
    }
    intervals.push_back({cur, _n-1});
    vector<vector<e>> vectors;
    for(auto [start, end] : intervals){
        vector<e> cc;
        for(int i=start; i<=end;i++) cc.push_back(_v[i]);
        vectors.push_back(cc);
    }
    int ans=0;
    for(vector<e> v : vectors){
        for(auto ee: v)cout<<ee.pos<<" "<<ee.w<<'\n';

        if(v.size()==1) {ans+=v[0].w; continue;}
        if(v.size()==2) {continue;}
        if(v.size()%2==0 && v.back().pos-v[0].pos<=k) {continue;}
        int n=v.size();
        v.insert(v.begin(), {0,0});
        vector<int> outOfRange(n+1,0);
        int lastElemI = 0;
        for(int i=2;i<=n;i++){
            while(v[i].pos-v[lastElemI+1].pos>k) lastElemI++;
            outOfRange[i]=lastElemI;
        }

        vector<int> even(n+1,0), odd(n+1,0); 

        even[1] = v[1].w;
        if(v[3].pos-v[1].pos<=k) even[2]=max(even[1], v[2].w);
        else even[2]=even[1];

        if(v[4].pos-v[2].pos<=k) if(v[3].pos-v[1].pos>k) odd[3]=v[3].w+v[1].w;
        // cout<<"before\n";
        // cout<<"odd: "; for(auto e: odd) cout<<e<<" ";cout<<'\n';
        // cout<<"even: "; for(auto e: even) cout<<e<<" ";cout<<'\n';
        for(int i=2;i<=n-1;i++){
            if(i%2==0){
                int x1= outOfRange[i+1];
                even[i+1] = max(even[i], odd[x1]+v[i+1].w);
                if(i+2<=n) {
                    int x2 = outOfRange[i+2];
                    if(i+3>n || v[i+3].pos-v[i+1].pos<=k) even[i+2] = max(even[i+1], odd[x2]+v[i+2].w);
                    else even[i+2]=even[i+1];
                }
            }else{
                int x1= outOfRange[i+1];
                odd[i+1] = max(odd[i], even[x1]+v[i+1].w);
                if(i+2<=n) {
                    int x2 = outOfRange[i+2];
                    if(i+3>n || v[i+3].pos-v[i+1].pos<=k) odd[i+2] = max(odd[i+1], even[x2]+v[i+2].w);
                    else odd[i+2]=odd[i+1];
                }
            }
            // cout<<"i="<<i<<'\n';
            // cout<<"odd: "; for(auto e: odd) cout<<e<<" ";cout<<'\n';
            // cout<<"even: "; for(auto e: even) cout<<e<<" ";cout<<'\n';
        }
        // cout<<"odd: "; for(auto e: odd) cout<<e<<" ";cout<<'\n';
        // cout<<"even: "; for(auto e: even) cout<<e<<" ";cout<<'\n';
        if(n%2==0) {
            // ans+=odd[outOfRange[n]];
            ans += odd.back();
        }
        else {
            // ans+=even[outOfRange[n]];
            ans+=even.back();
        }
        cout<<"------------------------\n";
    }

    return ans;
}
int main(){
    int type,n,k; cin>>type>>n>>k;
    vector<e> v(n);
    for(int i=0;i<n;i++)cin>>v[i].pos>>v[i].w;
    if(type==1) cout<<solve1(n,k,v)<<'\n';
    else cout<<solve2(n,k,v)<<'\n';
}