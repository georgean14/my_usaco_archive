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
set<pair<int,int>> s;
set<pair<int,int>> addedCows;
int isComfortable(int x,int y){ // -1 if cow is not comfortable, otherwise, 1: no cow up, 2: no cow down, 3: no cow right, 4: no cow left
    if(s.find(mp(x,y))==s.end()) return -1;
    int cowsAdj=0;
    bool l=false,r=false,u=false,d=false;
    if(s.find(mp(x+1, y))!=s.end()){
        // theres a cow on the right
        cowsAdj++;
        r=true;
    }
    if(s.find(mp(x-1, y))!=s.end()){
        // theres a cow on the left
        cowsAdj++;
        l=true;
    }
    if(s.find(mp(x, y+1))!=s.end()){
        // theres a cow up
        cowsAdj++;
        u=true;
    }
    if(s.find(mp(x, y-1))!=s.end()){
        // theres a cow down
        cowsAdj++;
        d=true;
    }
    if(cowsAdj==3) {
        if(!l) return 4;
        if(!r) return 3;
        if(!d) return 2;
        if(!u) return 1;
    }
    else return -1;
}
void makeUncomfortable(int x,int y){
    int c = isComfortable(x,y);
    if(c==-1) return;
    if(c==1){
        addedCows.insert(mp(x,y+1));
        s.insert(mp(x,y+1));
        makeUncomfortable(x,y+1);
        makeUncomfortable(x+1,y+1);
        makeUncomfortable(x-1,y+1);
        makeUncomfortable(x,y+2);
    }else if(c==2){
        addedCows.insert(mp(x,y-1));
        s.insert(mp(x,y-1));
        makeUncomfortable(x,y-1);
        makeUncomfortable(x+1,y-1);
        makeUncomfortable(x-1,y-1);
        makeUncomfortable(x,y-2);
    }else if(c==3){
        addedCows.insert(mp(x+1,y));
        s.insert(mp(x+1,y));
        makeUncomfortable(x+1,y);
        makeUncomfortable(x+1,y-1);
        makeUncomfortable(x+1,y+1);
        makeUncomfortable(x+2,y);
    }else if(c==4){
        addedCows.insert(mp(x-1,y));
        s.insert(mp(x-1,y));
        makeUncomfortable(x-1,y);
        makeUncomfortable(x-1,y-1);
        makeUncomfortable(x-1,y+1);
        makeUncomfortable(x-2,y);
    }
}
int main(){
    setIO();
    cin>>n;
    for(int i=0;i<n;i++){
        int x,y; cin>>x>>y;
        //check if the cuurent cow is comfortable
        //check if the cows around the current cow are comfortable
        s.insert(mp(x,y));
        for(auto e: s){
            makeUncomfortable(e.first,e.second);
        }
        cout<<addedCows.size()<<'\n';
        for(auto e: addedCows){
            s.erase(e);
        }
        addedCows.clear();
    }
}