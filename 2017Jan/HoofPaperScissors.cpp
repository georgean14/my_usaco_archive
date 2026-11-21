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
    setIO("hps");
    int n,k; cin>>n>>k;
    vector<int> v;
    for(int i=0;i<n;i++){
        char c; cin>>c;
        if(c=='P') v.push_back(0);
        if(c=='H') v.push_back(1);
        if(c=='S') v.push_back(2);
    }
    vector<vector<vector<int>>> dp(n);
    for(int i=0;i<n;i++){
        dp[i].resize(k+1);
        for(int j=0;j<k+1;j++) dp[i][j].resize(3,0);
    }
    for(int j=0;j<k+1;j++) for(int move=0;move<3;move++) dp[0][j][move] = (move == v[0]);
    for(int i=0;i<n-1;i++){
        for(int j=0;j<k+1;j++){
            for(int move=0;move<3;move++){ // prev move
                dp[i+1][j][move] = max(dp[i+1][j][move], dp[i][j][move] + (v[i+1]==move));
                if(move!=0 && j!=k) dp[i+1][j+1][0] = max(dp[i+1][j+1][0], dp[i][j][move] + (v[i+1]==0));
                if(move!=1 && j!=k) dp[i+1][j+1][1] = max(dp[i+1][j+1][1], dp[i][j][move] + (v[i+1]==1));
                if(move!=2 && j!=k) dp[i+1][j+1][2] = max(dp[i+1][j+1][2], dp[i][j][move] + (v[i+1]==2));
            }
        }
    }
    cout<<max(dp[n-1][k][0], max(dp[n-1][k][1], dp[n-1][k][2]));
}