#include<bits/stdc++.h>

using namespace std;

int main(){
    freopen("moobuzz.in", "r", stdin);
    freopen("moobuzz.out", "w", stdout);
    long long n; cin>>n;
    if(n%8==0) cout<< 15*(n/8)-1;
    else if(n%8==1) cout<< 15*(n/8)+1;
    else if(n%8==2) cout<< 15*(n/8)+2;
    else if(n%8==3) cout<< 15*(n/8)+4;
    else if(n%8==4) cout<< 15*(n/8)+7;
    else if(n%8==5) cout<< 15*(n/8)+8;
    else if(n%8==6) cout<< 15*(n/8)+11;
    else if(n%8==7) cout<< 15*(n/8)+13;
    return 0;
}