#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int mod=1e9+7;

void printMemory() {
    ifstream file("/proc/self/status");
    string line;

    while (getline(file, line)) {
        if (line.rfind("VmRSS:", 0) == 0 ||
            line.rfind("VmHWM:", 0) == 0) {
            cerr << line << '\n';
        }
    }
}
int main(){
    int n; cin>>n;
    vector<int> a(n),b(n),apsum(n+1,0),bpsum(n+1,0);
    for(int i=0;i<n;i++){ cin>>a[i]; apsum[i+1]=apsum[i]+a[i]; }
    for(int i=0;i<n;i++){ cin>>b[i]; bpsum[i+1]=bpsum[i]+b[i]; }

    vector<vector<int>> ans(n, vector<int>(n,0));

    vector<vector<vector<pair<int,int>>>> dp(n, vector<vector<pair<int,int>>>(n)); // , vector<pair<int,int>>(n, {0,0})

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){

            for(int k=0;k<i;k++){
                
            }

            if(i==0) if((apsum[i+1]*(j+1))<=(bpsum[j+1]*(i+1))) ans[i][j]++;
            else if(j==0) if((apsum[i+1]*(j+1))<=(bpsum[j+1]*(i+1))) ans[i][j]++; 

            for(int k=j+1;k<n;k++){
                dp[i][k].push_back({bpsum[k+1]-bpsum[j], ans[i][j]});
            }


        }
    }

    printMemory();
}