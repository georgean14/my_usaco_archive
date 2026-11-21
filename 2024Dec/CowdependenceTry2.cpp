#include<bits/stdc++.h>
using namespace std;
int main(){
    int n; cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++){ cin>>v[i]; v[i]--;}

    vector<vector<int>> vec(n);

    for(int i=0;i<n;i++) vec[v[i]].push_back(i);

    int lowest=INT32_MAX;
    vector<int> t;

    for(int i=0;i<n;i++){
        for(int j=0;j<vec[i].size();j++){
            
        }
    }
}