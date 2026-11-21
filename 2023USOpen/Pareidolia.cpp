#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    string _s,s; cin>>_s;
    int n=_s.size(),total=0;
    vector<int> _v(n),v;
    for(int i=0;i<n;i++){cin>>_v[i]; total+=_v[i];}

    for(int i=0;i<n;i++){
        if((_s[i]=='b')||(_s[i]=='e')||(_s[i]=='s')||(_s[i]=='i')){
            s.push_back(_s[i]);
            v.push_back(_v[i]);
        }
    }
    n=s.size();

    cout<<"new s = "<<s<<'\n';

    int maxOccur=0;

    int letron=0; //0,1,2,3,4,5
    for(int i=0;i<n;i++){
        if(letron==0 && (s[i]=='b')) letron++;
        else if(letron==1 && (s[i]=='e')) letron++;
        else if(letron==2 && (s[i]=='s')) letron++;
        else if(letron==3 && (s[i]=='s')) letron++;
        else if(letron==4 && (s[i]=='i')) letron++;
        else if(letron==5 && (s[i]=='e')) { letron=0; maxOccur++; }
    }

    cout<<maxOccur<<'\n';

    vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(6, vector<int>(maxOccur+1,INT32_MIN)));
    dp[0][0][0]=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<6;j++){
            for(int k=0;k<=maxOccur;k++){
                if(dp[i][j][k]==INT32_MIN) continue;
                if(j==0) if(s[i]=='b') dp[i+1][j+1][k]=max(dp[i+1][j+1][k], dp[i][j][k]+v[i+1]);
                if(j==1) if(s[i]=='e') dp[i+1][j+1][k]=max(dp[i+1][j+1][k], dp[i][j][k]+v[i+1]);
                if(j==2) if(s[i]=='s') dp[i+1][j+1][k]=max(dp[i+1][j+1][k], dp[i][j][k]+v[i+1]);
                if(j==3) if(s[i]=='s') dp[i+1][j+1][k]=max(dp[i+1][j+1][k], dp[i][j][k]+v[i+1]);
                if(j==4) if(s[i]=='i') dp[i+1][j+1][k]=max(dp[i+1][j+1][k], dp[i][j][k]+v[i+1]);
                if(j==5) if(s[i]=='e') dp[i+1][0][k+1]=max(dp[i+1][0][k+1], dp[i][j][k]+v[i+1]);

                dp[i+1][j][k]=max(dp[i+1][j][k], dp[i][j][k]);
            }
        }
    }

    int maxans=0;
    for(int i=0;i<6;i++) {
        printf("dp[%d][%d][%d]=%d\n", n,i,maxOccur, dp[n][i][maxOccur]);
        maxans=max(maxans, dp[n][i][maxOccur]);
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<6;j++){
            for(int k=0;k<=maxOccur;k++){
                printf("dp[%d][%d][%d]=%d\n", i,j,k, dp[i][j][k]);
            }
        }
    }
    cout<<total-maxans<<'\n';
}
//bessiebessie