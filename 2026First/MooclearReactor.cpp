#include<bits/stdc++.h>
using namespace std;
using ll = long long;
void solve(){
    int n,m; cin>>n>>m;
    vector<ll> l(n), r(n);
    for(int i=0;i<n;i++)cin>>l[i];
    for(int i=0;i<n;i++)cin>>r[i];
    vector<vector<pair<int,ll>>> adj(n);
    for(int i=0;i<m;i++){
        int x,y,z; cin>>x>>y>>z;
        x--;y--;
        adj[x].push_back({y,z});
        adj[y].push_back({x,z});
    }
    vector<int> sign(n,0), constant(n,0);
    int ans=0;
    for(int i=0;i<n;i++){
        if(sign[i]!=0)continue;
        queue<int> q;
        q.push(i);
        sign[i]=1;
        ll xVal=INT64_MAX;
        set<int> allTerms{i};
        while(!q.empty()){
            int x=q.front(); q.pop();
            // cout<<"here x="<<x<<'\n';
            for(auto e: adj[x]){
                if(sign[e.first]==0){
                    sign[e.first]=-1*sign[x];
                    constant[e.first]=e.second-constant[x];
                    q.push(e.first);
                    allTerms.insert(e.first);
                }else if(sign[e.first]==1){
                    if(sign[x]==-1){
                        if((e.second-constant[x])!=constant[e.first]){
                            cout<<-1<<'\n';
                            return;
                        }
                    }else{
                        ll t=e.second-constant[x]-constant[e.first];
                        // printf("e.second = %d, constant[x] = %d, constant[e.first]=%d\n", e.second, constant[x], constant[e.first]);
                        if(t%2==1){
                            cout<<-1<<'\n';
                            return;
                        }
                        if((t/2)!=xVal && xVal!=INT64_MAX){
                            cout<<-1<<'\n';
                            return;
                        }
                        // printf("setting xVal to %d\n", t/2);
                        xVal=t/2;
                    }
                }else{
                    if(sign[x]==1){
                        if((e.second-constant[x])!=constant[e.first]){
                            cout<<-1<<'\n';
                            return;
                        }
                    }else{
                        ll t=constant[e.first]-(e.second-constant[x]);
                        if(t%2==1){
                            cout<<-1<<'\n';
                            return;
                        }
                        if((t/2)!=xVal && xVal!=INT64_MAX){
                            cout<<-1<<'\n';
                            return;
                        }
                        // printf("setting xVal to %d\n", t/2);
                        xVal=t/2;
                    }
                }
            }
        }
        cout<<"all terms: ";for(auto e: allTerms)cout<<e<<" ";cout<<'\n';
        cout<<"x-value = "<<xVal<<'\n';
        if(xVal==INT64_MAX){
            for(auto i: allTerms) {
                l[i]-=constant[i];
                r[i]-=constant[i];
                if(sign[i]==-1){
                    swap(l[i], r[i]);
                    l[i]*=-1; r[i]*=-1;
                }
            }
            vector<pair<ll,int>> t;
            for(auto i : allTerms){
                t.push_back({l[i], 1});
                t.push_back({r[i]+1, -1});
            }
            // cout<<"t: \n"; for(auto e: t)cout<<e.first<<" "<<e.second<<'\n';
            sort(t.begin(),t.end());
            int c=0, tans=0;
            for(auto e: t){
                c+=e.second;
                tans=max(tans, c);
            }
            ans+=tans;
        }else{
            vector<ll> values(n);
            for(auto i: allTerms) values[i] = sign[i]*xVal+constant[i];
            for(auto i: allTerms) if(values[i]<=r[i] && values[i]>=l[i]) ans++;
        }
        // for(auto e: sign)cout<<e<<" ";cout<<'\n';
        // for(auto e: constant)cout<<e<<" ";cout<<'\n';
    }
    cout<<ans<<'\n';
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}