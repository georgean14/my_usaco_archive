#include<bits/stdc++.h>
using namespace std;
int main(){
    string s; cin>>s;
    map<char, int> m;
    int N =0;
    for(char c: s) if(m.find(c)==m.end()){ m.insert({c, N}); N++; }
    vector<vector<int>> cnt(N, vector<int>(N,0));
    for(int i=0;i<s.size()-1;i++) cnt[m[s[i]]][m[s[i+1]]]++;
    vector<int> dp((1<<N), 1e9); dp[0]=0;
    for(int mask=1;mask<(1<<N);mask++){
        for(int lastbit=0;lastbit<N;lastbit++){
            if(!((mask>>lastbit)&1)) continue;
            int val=dp[mask&~(1<<lastbit)]; 
            for(int bit=0;bit<N;bit++) if((mask>>bit)&1) val+=cnt[bit][lastbit];
            dp[mask]=min(dp[mask], val);
        }
    }
    cout<<dp[(1<<N)-1]+1<<'\n';
}