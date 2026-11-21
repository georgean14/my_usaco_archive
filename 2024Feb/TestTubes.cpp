#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void pushStack(stack<int>& a, int val){
    if(a.empty()) a.push(val);
    else if(a.top()!=val) a.push(val);
}

void solve(){
    int n,p;cin>>n>>p;
    stack<int> a,b,c;
    int firstA, firstB;
    for(int i=0;i<n;i++){
        char c; cin>>c;
        c-='1';
        if(a.empty()) firstA= c;
        pushStack(a, c);
    }
    for(int i=0;i<n;i++){
        char c; cin>>c;
        c-='1';
        if(b.empty()) firstB= c;
        pushStack(b, c);
    }
    int aNum=1, bNum=2;
    if(a.size()<b.size()){
        c=a;
        a=b;
        b=c;
        while(!c.empty()) c.pop();
        aNum=2;
        bNum=1;
        int t = firstA;
        firstA = firstB;
        firstB = t;
    }

    // printf("anum = %d, bnum = %d, b.size() = %d\n", aNum, bNum,(int)b.size());

    int ans=0;
    vector<pair<int,int>> ansv;
    if(firstA==firstB){ // same bases
        while(b.size()!=1){
            pushStack(c, b.top());
            if(p!=1) ansv.push_back(mp(bNum, 3));
            ans++;
            b.pop();
        }
        if(b.size()==1){ // done
            while(!a.empty()){
                if(a.top()!=firstB){
                    if(p!=1) ansv.push_back(mp(aNum,3));
                    ans++;
                    pushStack(c, a.top());
                }else{
                    if(p!=1) ansv.push_back(mp(aNum,bNum));
                    ans++;
                }
                a.pop();
            }
            while(!c.empty()){
                if(c.top()==firstB){
                    if(p!=1) ansv.push_back(mp(3,bNum));
                    ans++;
                }else{
                    if(p!=1) ansv.push_back(mp(3,aNum));
                    ans++;
                }
                c.pop();
            }
            cout<<ans<<'\n';
            if(p!=1){   
                for(auto e: ansv){
                    cout<<e.first<<" "<<e.second<<'\n';
                }
            }
            return;
        }
    }else{ // idfferent basees
        while(b.size()!=1){
            pushStack(c, b.top());
            if(p!=1) ansv.push_back(mp(bNum, 3));
            ans++;
            b.pop();
        }
        if(b.size()==1){ // done
            while(a.size()>1){
                if(a.top()!=firstB){
                    if(p!=1) ansv.push_back(mp(aNum,3));
                    ans++;
                    pushStack(c, a.top());
                }else{
                    if(p!=1) ansv.push_back(mp(aNum,bNum));
                    ans++;
                }
                a.pop();
            }
            while(!c.empty()){
                if(c.top()==firstB){
                    if(p!=1) ansv.push_back(mp(3,bNum));
                    ans++;
                }else{
                    if(p!=1) ansv.push_back(mp(3,aNum));
                    ans++;
                }
                c.pop();
            }
            cout<<ans<<'\n';
            if(p!=1){   
                for(auto e: ansv){
                    cout<<e.first<<" "<<e.second<<'\n';
                }
            }
            return;
        }
    }
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t; cin>>t;
    for(int i=0;i<t;i++) solve();
}
/*
1
15 2
212121212121212
212111111111111
*/