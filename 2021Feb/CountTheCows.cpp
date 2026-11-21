#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll pow3[40];
ll solveAmt(ll diff){
    diff=max(diff,-diff);
    if(diff%2==1){ return 0; }
    int n=0; while(diff>=pow3[n]) n++;
    int nn=n; ll mul=1;
    while(nn>0){
        if(diff<=(pow3[nn-1]-1)) mul*=3;
        else{ diff-=(2*pow3[nn-1]); diff=max(diff,-diff); }
        nn--;
    }
    return mul;
}
ll solve(ll x, ll y){
    if(x<0 || y<0)return 0;
    int n=0;
    while((y-x)>=pow3[n]) n++;
    ll ans=0,t= min(x/(pow3[n]),y/(pow3[n])), z=solveAmt(y-x); ans+=z*t;
    x-=(t*pow3[n]); y-=(t*pow3[n]);
    while(n>0){
        if((y-x)>=(pow3[n])) return ans;
        else if((y-x)>=(pow3[n-1])){
            if(y>=(pow3[n]) || x>=(pow3[n-1])) return ans+solveAmt(y-x);
            else{
                y-=(2*pow3[n-1]);
                if(x>y)swap(x,y);
                n--;
                if(x<0||y<0) return ans;
            }
        }else return ans+solve(x,y);
    }
    return ans+1;
}
int main(){
    ll tt=1;pow3[0]=1;
    for(int i=1;i<40;i++) pow3[i]=pow3[i-1]*3;
    int q; cin>>q;
    for(int qq=0;qq<q;qq++){
        ll d,x,y; cin>>d>>x>>y;
        if((x-y)%2==1||(x-y)%2==-1){ cout<<0<<'\n'; continue; }
        if(x>y)swap(x,y);
        ll xa=solve(x+d, y+d), xb=solve(x-1,y-1);
        if(x==0||y==0)xb=0;
        cout<<xa-xb<<'\n';
    }
}