#include<bits/stdc++.h>
    
using namespace std;
    
using ll = long long;

int main(){
    int n, q; cin>>n>>q;
    map<pair<int,int>, int> c1c2,c1c3,c2c3; //first value is the coordinate vlaue, second value is index
    int ans=0;
    for(int i=0;i<q;i++){
        int a,b,c; cin>>a>>b>>c;
        int tans=0;

        c1c2[{a,b}]++;
        if(c1c2[{a,b}]==n) tans++;

        c1c3[{a,c}]++;
        if(c1c3[{a,c}]==n) tans++;

        c2c3[{b,c}]++;
        if(c2c3[{b,c}]==n) tans++;
        ans+=tans;
        cout<<ans<<endl;
    }
}

// or 

/*
#include <bits/stdc++.h>
using namespace std;
 
int main(){
    int n, q;
    cin >> n >> q;
 
    vector<vector<vector<int>>> cnt(3, vector<vector<int>>(n, vector<int>(n, n)));
    int ans = 0;
 
    while (q--){
        int x, y, z;
        cin >> x >> y >> z;
 
        for (auto [dim, a, b] : {array<int, 3>{0, y, z}, array<int, 3>{1, x, z}, array<int, 3>{2, x, y}})
            if (!(--cnt[dim][a][b]))
                ans++;
        
        cout << ans << "\n";
    }
}

*/