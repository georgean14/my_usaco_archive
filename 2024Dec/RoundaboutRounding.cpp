#include<bits/stdc++.h>
    
using namespace std;
    
using ll = long long;
int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    for(int i=0;i<t;i++){
        ll n;
        cin>>n;

        if(n<=44){
            cout<<0<<endl;
            continue;
        }
        else if(n<=49){
            cout<<n-44<<endl;
            continue;
        }
        else if(n<=444){
            cout<<5<<endl;
            continue;
        }
        else if(n<=499){
            cout<<n-444 + 5<<endl;
            continue;
        }
        else if(n<=4444){
            cout<<5+55<<endl;
        }
        else if(n<=4999){
            cout<<n-4444 + 5 + 55<<endl;
        }
        else if(n<=44444){
            cout<<5+55+555<<endl;
        }
        else if(n<=49999){
            cout<<n-44444 + 5 + 55 + 555<<endl;
        }
        else if(n<=444444){
            cout<<5+55+555+5555<<endl;
        }
        else if(n<=499999){
            cout<<n-444444 + 5 + 55 + 555 + 5555<<endl;
        }
        else if(n<=4444444){
            cout<<5+55+555+5555+55555<<endl;
        }
        else if(n<=4999999){
            cout<<n-4444444 + 5 + 55 + 555 + 5555 + 55555<<endl;
        }
        else if(n<=44444444){
            cout<<5+55+555+5555+55555+555555<<endl;
        }
        else if(n<=49999999){
            cout<<n-44444444 + 5 + 55 + 555 + 5555 + 55555 + 555555<<endl;
        }
        else if(n<=444444444){
            cout<<5+55+555+5555+55555+555555+5555555<<endl;
        }
        else if(n<=499999999){
            cout<<n-444444444 + 5 + 55 + 555 + 5555 + 55555 + 555555 + 5555555<<endl;
        }
        else if(n<=4444444444){
            cout<<5+55+555+5555+55555+555555+5555555+55555555<<endl;
        }
    }
}