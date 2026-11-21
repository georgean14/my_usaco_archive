#include <bits/stdc++.h>
using namespace std;
vector<int> parent,sizes;
int find(int x) { return parent[x]==x?x:(parent[x]=find(parent[x])); }
bool merge(int a, int b){
    a=find(a); b=find(b);   
    if (a==b) return false;
    if (sizes[a]<sizes[b]) { swap(a, b); }
    sizes[a]+=sizes[b];
    parent[b]=a;
    return true;
}
struct e{ int c,p1,p2,p3,p4,i; };
bool csort(e a, e b){  return a.c<b.c; }
int main(){
    int n; cin>>n;
    vector<e> v(n); 
    vector<vector<int>> portal(2*n);
    for(int i=0;i<n;i++) {
        cin>>v[i].c>>v[i].p1>>v[i].p2>>v[i].p3>>v[i].p4;
        v[i].p1--; v[i].p2--; v[i].p3--; v[i].p4--; v[i].i=i;
        portal[v[i].p1].push_back(2*i); portal[v[i].p2].push_back(2*i);
        portal[v[i].p3].push_back(2*i+1); portal[v[i].p4].push_back(2*i+1);
    }
    for(int i=0;i<2*n;i++){ parent.push_back(i); sizes.push_back(1); }
    for(auto e: portal) merge(e[0], e[1]);
    sort(v.begin(),v.end(), csort);
    int ans=0;
    for(int i=0;i<n;i++){
        if(find(2*v[i].i)!=find(2*v[i].i+1)){
            ans+=v[i].c;
            merge(2*v[i].i, 2*v[i].i+1);
        }
    }
    cout<< ans;
}