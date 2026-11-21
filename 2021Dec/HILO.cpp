#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<int> inc, dec; // dec -> hi, inc -> lo
    
    int highestPopped=0, lowestPopped=n+1; // highest -> hi, lowest -> lo
    vector<int> a(n+1, 0); // 0-> lo, 1->hi
    vector<int> ans(n+1,0);
    vector<pair<int,int>> intervalAnswers;
    vector<int> diff(n+2,0);
    for(int i=0;i<n;i++){
        while(!inc.empty() && inc.back()>v[i]){
            inc.pop_back();
        }
        if(!inc.empty())lowestPopped=inc.back();
        else lowestPopped=n+1;
        inc.push_back(v[i]);
        // lo interval: from v[i] to lowestPopped
        cout<<"lo interval: ( "<<v[i]<<", "<<lowestPopped-1<<" )\n";
        for(int j=v[i]; j<lowestPopped;j++){
            if(a[j]==1) ans[j]++;
            a[j]=0;
        }

        while(!dec.empty() && dec.back()<v[i]){
            dec.pop_back();
        }
        if(!dec.empty())highestPopped=dec.back();
        else highestPopped=0;
        dec.push_back(v[i]);
        // hi interval: from highestPopped to v[i]
        cout<<"high interval: ( "<<highestPopped<<", "<<v[i]-1<<" )\n";
        for(int j=highestPopped; j<v[i];j++){
            a[j]=1;
        }
    }
    for(auto e: ans)cout<<e<<'\n';
}