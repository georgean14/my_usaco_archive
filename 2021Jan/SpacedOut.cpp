#include<bits/stdc++.h>

using namespace std;

int n;
vector<vector<int>> a;
int main(){
    cin>>n;
    a.resize(n);
    int horizontalAnswer = 0, verticalAnswer=0;
    for(int i=0;i<n;i++){
        int a1=0, a2=0;
        for(int j=0;j<n;j++){
            int x; cin>>x;
            a[i].push_back(x);
            if(j%2==0) a1+=x;
            else a2+=x;
        }
        horizontalAnswer+=max(a1,a2);
    }
    for(int j=0;j<n;j++){
        int a1=0,a2=0;
        for(int i=0;i<n;i++){
            if(i%2==0) a1+=a[i][j];
            else a2+=a[i][j];
        }
        verticalAnswer+=max(a1,a2);
    }
    cout<<max(horizontalAnswer, verticalAnswer);
}