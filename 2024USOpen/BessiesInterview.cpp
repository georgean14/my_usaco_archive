#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

vector<int> parent;

int find(int x){
    if(x==parent[x]) return x;
    else return parent[x] = find(parent[x]);
}

void join(int a, int b){
    int c = find(a);
    int d = find(b);
    if(c!=d) parent[d]=c;
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n,k;
    cin>>n>>k;
    vector<ll> v(n);
    parent.resize(k);
    for(int i=0;i<n;i++) cin>>v[i];
    
    multimap<ll, int> m;

    for(int i=0;i<k;i++){
        m.insert(mp(v[i],i));
        parent[i]=i;
    }

    for(int i=k;i<n;i++){
        auto lastIt = m.end();
        --lastIt;
        for(auto it = m.begin(); it!=lastIt; ++it){
            auto afterIt = it;
            ++afterIt;
            if(it->first == afterIt->first) join(it->second, afterIt->second);
            else break;
        }
        pair<ll,int> p1 = mp(m.begin()->first, m.begin()->second);
        m.erase(m.begin());
        m.insert(mp(v[i]+p1.first, p1.second));

    }

    int correctRoot = find(m.begin()->second);
    cout<<m.begin()->first<<'\n';
    for(int i=0;i<k;i++){
        if(find(i)==correctRoot) cout<<1;
        else cout<<0;
    }
}