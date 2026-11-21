#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void setIO(string name = "") {
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	if ((int)(name.size())) {
		freopen((name + ".in").c_str(), "r", stdin);
		freopen((name + ".out").c_str(), "w", stdout);
	}
}

int n;
vector<vector<int>> original, smaller, same;

int main(){
    setIO();
    cin>>n;
    original.resize(n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int x; cin>>x;
            original[i].push_back(x);
        }
    }
    smaller.resize(n+1);
    same.resize(n+1);
    for(int i=0;i<n+1;i++){
        smaller[i].resize(n+1);
        same[i].resize(n+1);
        smaller[i].push_back(0);
        same[i].push_back(0);
        
    }
    for(int i=1;i<n+1;i++){
        smaller[0][i]=0;
        same[0][i]=0;
    }
    for(int i=1;i<n+1;i++){
        for(int j=1;j<n+1;j++){
            smaller[i][j] = smaller[i-1][j]+smaller[i][j-1]-smaller[i-1][j-1] + (original[i-1][j-1]<100);
            same[i][j] = same[i-1][j]+same[i][j-1]-same[i-1][j-1] + (original[i-1][j-1]==100);
        }
    }
    ll ans=0;
    for(int i=1;i<n+1;i++){
        for(int j=i;j<n+1;j++){
            for(int k=1;k<n+1;k++){
                for(int l=k;l<n+1;l++){
                    if(smaller[j][l] - smaller[i-1][l] - smaller[j][k-1] + smaller[i-1][k-1]>0) break; // smaller exists
                    if(same[j][l] - same[i-1][l] - same[j][k-1] + same[i-1][k-1]>0) ans++;
                }
            }
        }
    }
    cout<<ans;
}