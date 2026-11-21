#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int INF=1e6+5;
struct e{ int xr,yl,yr; };
int euclidean_dist(int x, int y){
    ll d2=1ll*x*x+1ll*y*y, d=sqrtl(d2);
    while((d+1)*(d+1)<=d2) d++;
    while(d*d>d2) d--;
    return d;
}
int getdist(int x,int y, int xl, int xr, int yl, int yr){
    int xp, yp;
    if(x>=xl && x<=xr)xp=x;
    else if(abs(x-xl)<abs(x-xr)) xp=xl;
    else xp=xr;

    if(y>=yl && y<=yr)yp=y;
    else if(abs(y-yl)<abs(y-yr)) yp=yl;
    else yp=yr;

    return euclidean_dist(xp,yp)+abs(x-xp)+abs(y-yp);
}
int main(){
    int n,t,x,y; cin>>n>>t>>x>>y;
    vector<vector<pair<int,int>>> upd(t);
    for(int i=0;i<n;i++){
        int a,b,c; cin>>a>>b>>c;
        upd[a].push_back({b,c});
    }
    multiset<ll> ans; ans.insert(euclidean_dist(x,y));
    map<int, e> xint; xint.insert({0,{INF,0,INF}});
    map<int, map<int,e>::iterator>yint; yint[0]=xint.begin();

    for(int i=0;i<t;i++){
        for(pair<int,int> coord: upd[i]){
            auto xit=xint.upper_bound(coord.first); xit--;
            auto temp=yint.upper_bound(coord.second); temp--;
            auto yit=temp->second;

            coord.first=min(coord.first, xit->second.xr);
            coord.second=min(coord.second, yit->second.yr);
            
            if(xit->first<yit->first){

                auto temp_it = xit; temp_it++;
                int ypart1=temp_it->second.yl, ypart2=yit->second.yl;
                auto ypart1it = yint.find(ypart1), ypart2it = yint.find(ypart2);

                for(auto t_it = temp_it; t_it!=yit; t_it++){
                    ans.erase(ans.find(getdist(x,y,t_it->first,t_it->second.xr,t_it->second.yl,t_it->second.yr)));
                }

                yint.erase(ypart1it, ypart2it);
                xint.erase(temp_it, yit);

                int a=xit->first, b=xit->second.yl, c=xit->second.yr;
                ans.erase(ans.find(getdist(x,y,xit->first,xit->second.xr,xit->second.yl,xit->second.yr)));
                yint.erase(xit->second.yl);
                xint.erase(xit);
                if(a<coord.first && b<c){
                    ans.insert(getdist(x,y,a,coord.first,b,c));
                    auto firstit = xint.insert({a,{coord.first,b,c}}).first;
                    yint[b]=firstit;
                }

                a=yit->second.yr, b=yit->first, c=yit->second.xr;
                ans.erase(ans.find(getdist(x,y,yit->first,yit->second.xr,yit->second.yl,yit->second.yr)));
                yint.erase(yit->second.yl);
                xint.erase(yit);
                if(coord.second<a && b<c){
                    ans.insert(getdist(x,y,b,c,coord.second,a));
                    auto firstit = xint.insert({b,{c,coord.second,a}}).first;
                    yint[coord.second]=firstit;
                }

            }else if(xit->first==yit->first){

                int a=xit->first, b=xit->second.xr, c=xit->second.yl, d=xit->second.yr;
                ans.erase(ans.find(getdist(x,y,xit->first,xit->second.xr,xit->second.yl,xit->second.yr)));
                yint.erase(xit->second.yl);
                xint.erase(xit);
                if(a<coord.first && c<coord.second){
                    ans.insert(getdist(x,y,a,coord.first,c,coord.second));
                    auto firstit = xint.insert({a,{coord.first,c,coord.second}}).first;
                    yint[c]=firstit;
                }
                if(b>coord.first && d>coord.second){
                    ans.insert(getdist(x,y,coord.first,b,coord.second,d));
                    auto secondit = xint.insert({coord.first,{b,coord.second,d}}).first;
                    yint[coord.second]=secondit;
                }
            }else{

                auto temp_it = yit; temp_it++;
                int ypart1=temp_it->second.yl, ypart2=xit->second.yl;
                auto ypart1it = yint.find(ypart1), ypart2it = yint.find(ypart2);

                for(auto t_it = temp_it; t_it!=xit; t_it++){
                    ans.erase(ans.find(getdist(x,y,t_it->first,t_it->second.xr,t_it->second.yl,t_it->second.yr)));
                }

                yint.erase(ypart1it, ypart2it);
                xint.erase(temp_it, xit);

                int a=xit->second.xr, b=xit->second.yl, c=xit->second.yr;
                ans.erase(ans.find(getdist(x,y,xit->first,xit->second.xr,xit->second.yl,xit->second.yr)));
                yint.erase(xit->second.yl);
                xint.erase(xit);
                if(coord.first<a && b<c){
                    ans.insert(getdist(x,y,coord.first,a,b,c));
                    auto firstit = xint.insert({coord.first,{a,b,c}}).first;
                    yint[b]=firstit;
                }

                a=yit->second.yl, b=yit->first, c=yit->second.xr;
                ans.erase(ans.find(getdist(x,y,yit->first,yit->second.xr,yit->second.yl,yit->second.yr)));
                yint.erase(yit->second.yl);
                xint.erase(yit);
                if(a<coord.second && b<c){
                    ans.insert(getdist(x,y,b,c,a,coord.second));
                    auto firstit = xint.insert({b,{c,a,coord.second}}).first;
                    yint[a]=firstit;
                }
            }
        }
        cout<<*ans.begin()<<'\n';
    }
}

