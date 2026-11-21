#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void pushStack(stack<int>& a, int val){
    if(a.empty()) a.push(val);
    else if(a.top()!=val) a.push(val);
}

void moveStuff(stack<int>& stack1, stack<int>& stack2, int& ans, vector<pair<int,int>>& ansv, int& aNum, int& bNum, int& p){
    pushStack(stack2, stack1.top());
    stack1.pop();
    if(p!=1) ansv.push_back(mp(aNum, bNum));
    ans++;
}

void solve(){
    int n,p;cin>>n>>p;
    stack<int> a,b,c;
    int firstA, firstB;
    for(int i=0;i<n;i++){
        char cc; cin>>cc;
        cc-='1';
        if(a.empty()) firstA= cc;
        pushStack(a, cc);
    }
    for(int i=0;i<n;i++){
        char cc; cin>>cc;
        cc-='1';
        if(b.empty()) firstB= cc;
        pushStack(b, cc);
    }
    int aNum=1, bNum=2, cNum=3;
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

    // stack<int> aprint = a, bprint = b;
    // cout<<"a: ";
    // while(!aprint.empty()){
    //     cout<<aprint.top();
    //     aprint.pop();

    // }
    // cout<<endl;
    // cout<<"b: ";
    // while(!bprint.empty()){
    //     cout<<bprint.top();
    //     bprint.pop();
    // }
    // cout<<endl;


    // printf("anum = %d, bnum = %d, b.size() = %d\n", aNum, bNum,(int)b.size());

    int ans=0;
    vector<pair<int,int>> ansv;
    if(firstA==firstB){ // same bases
        if(a.top()==firstB){
            if(a.top()==b.top()){
                moveStuff(b,a,ans,ansv,bNum, aNum,p);
            }
        }else{
            moveStuff(a,c, ans,ansv,aNum, cNum,p);
        }

        while(!b.empty()){
            if(b.top()==a.top()){
                moveStuff(b,a,ans,ansv, bNum, aNum,p);
            }else{
                moveStuff(b,c,ans,ansv, bNum, cNum,p);
            }
        }

        moveStuff(c,b,ans,ansv, cNum, bNum,p);

        while(a.size()>1){
            if(a.top()==b.top()){
                moveStuff(a,b,ans,ansv, aNum, bNum,p);
            }
            else{
                moveStuff(a, c, ans,ansv,aNum, cNum, p);
            }
        }

        while(!c.empty()){
            if(c.top()==a.top()){
                moveStuff(c,a,ans,ansv,cNum, aNum,p);
            }else{
                moveStuff(c,b,ans,ansv,cNum, bNum,p);
            }
        }
        cout<<ans<<'\n';
        if(p!=1){   
            for(auto e: ansv){
                cout<<e.first<<" "<<e.second<<'\n';
            }
        }
        return;
    }else{ // idfferent basees
        if(b.top()==firstB){
            if(b.top()==a.top()){
                moveStuff(b,a,ans, ansv, bNum, aNum,p);
                moveStuff(b,c,ans, ansv, bNum, cNum, p);
            }else{
                moveStuff(a,c, ans, ansv, aNum, cNum, p);
            }
        }else{
            moveStuff(b,c,ans,ansv, bNum, cNum, p);
        }
        while(b.size()>1){
            if(b.top()!=a.top()){
                //b to 3
                moveStuff(b,c, ans,ansv,bNum, cNum,p);
            }
            else {
                //b to a
                moveStuff(b,a, ans,ansv,bNum, aNum,p);
            }
        }
        while(a.size()>1){
            if(a.top()!=b.top()){
                moveStuff(a,c, ans,ansv, aNum, cNum, p);
            }else{
                moveStuff(a,b, ans,ansv, aNum, bNum, p);
            }
        }
        while(!c.empty()){
            if(c.top()==a.top()){
                moveStuff(c,a,ans,ansv,cNum, aNum,p);
            }else{
                moveStuff(c,b,ans,ansv,cNum, bNum,p);
            }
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

int main(){
	// ios_base::sync_with_stdio(false);
    // cin.tie(0);
    int t; cin>>t;
    for(int i=0;i<t;i++) solve();
}
/*
1
15 2
212121212121212
212111111111111
*/