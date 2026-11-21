#include<bits/stdc++.h>

using namespace std;

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

int main(){
    setIO("teamwork");
    int n,k;cin>>n>>k;
    vector<int> v(n);
    for(int i=0;i<n;i++)cin>>v[i];
    vector<int> dp(n+1);
    dp[0]=0;
    for(int i=0;i<n;i++){
        int maxSoFar=0;
        for(int len =1;len<=k;len++){
            if(i-len+1>=0) maxSoFar = max(maxSoFar, v[i-len+1]);
            if(i-len+1>=0) dp[i+1] = max(dp[i+1], dp[i-len+1]+maxSoFar*len);
        }
    }
    cout<<dp[n];
}