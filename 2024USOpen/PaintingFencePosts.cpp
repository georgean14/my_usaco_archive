#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

struct point{
    ll x,y;
    int idx;
};

int main(){
	// ios_base::sync_with_stdio(false);
    // cin.tie(0);
    int n,p; cin>>n>>p;
    vector<int> ans(p,0);
    vector<point> v;
    vector<pair<int,int>> connected(p, mp(-1,-1));
    map<int,map<int,int>> xKey;
    map<int,map<int,int>> yKey;
    for(int i=0;i<p;i++){
        ll x,y;cin>>x>>y;
        v.push_back({x,y,i});
        xKey[x].insert(mp(y,i));
        yKey[y].insert(mp(x,i));
    }
    for(auto e: xKey){
        for(auto ee: e.second){
            if(connected[ee.second].first==-1){
                connected[yKey[ee.first].upper_bound(e.first)->second].first = ee.second;
                connected[ee.second].first = yKey[ee.first].upper_bound(e.first)->second;
            }
        }
    }
    for(auto e: yKey){
        for(auto ee: e.second){
            if(connected[ee.second].second==-1){
                connected[xKey[ee.first].upper_bound(e.first)->second].second = ee.second;
                connected[ee.second].second = xKey[ee.first].upper_bound(e.first)->second;
            }
        }
    }
    for(int cow=0;cow<n;cow++){
        pair<int,int> p1,p2;
        cin>>p1.first>>p1.second;
        cin>>p2.first>>p2.second;
        int p1_post1,p1_post2,p2_post1, p2_post2;
        
        bool p1_enPoint = false, p2_enPoint = false;

        if(yKey.find(p1.second)!=yKey.end()){
            auto findIt = yKey[p1.second].find(p1.first);
            if(findIt!=yKey[p1.second].end()){
                // cout<<"found\n";
                p1_post1 = findIt->second;
                p1_post2 = findIt->second;
                p1_enPoint=true;
            }else
            {
                auto upperBoundIt = yKey[p1.second].upper_bound(p1.first);
                if(upperBoundIt != yKey[p1.second].end() && upperBoundIt != yKey[p1.second].begin()){
                    auto belowBoundIt = upperBoundIt;
                    belowBoundIt--;
                    if(connected[upperBoundIt->second].first == belowBoundIt->second){
                        p1_post1 = belowBoundIt->second;
                        p1_post2 = upperBoundIt->second;
                    }
                }
            }
        }
        if(xKey.find(p1.first)!=xKey.end() && !p1_enPoint){
            auto upperBoundIt = xKey[p1.first].upper_bound(p1.second);
            if(upperBoundIt != xKey[p1.first].end() && upperBoundIt != yKey[p1.first].begin()){
                auto belowBoundIt = upperBoundIt;
                belowBoundIt--;
                if(connected[upperBoundIt->second].second == belowBoundIt->second){
                    p1_post1 = belowBoundIt->second;
                    p1_post2 = upperBoundIt->second;
                }
            }
        }
        if(yKey.find(p2.second)!=yKey.end()){
            auto findIt = yKey[p2.second].find(p2.first);
            if(findIt!=yKey[p2.second].end()){
                p2_post1 = findIt->second;
                p2_post2 = findIt->second;
                p2_enPoint = true;
            }else{
                auto upperBoundIt = yKey[p2.second].upper_bound(p2.first);
                if(upperBoundIt != yKey[p2.second].end() && upperBoundIt != yKey[p2.second].begin()){
                    auto belowBoundIt = upperBoundIt;
                    belowBoundIt--;
                    if(connected[upperBoundIt->second].first == belowBoundIt->second){
                        p2_post1 = belowBoundIt->second;
                        p2_post2 = upperBoundIt->second;
                    }
                }
            }
        }
        if(xKey.find(p2.first)!=xKey.end() && !p2_enPoint){
            auto upperBoundIt = xKey[p2.first].upper_bound(p2.second);
            if(upperBoundIt != xKey[p2.first].end() && upperBoundIt != yKey[p2.first].begin()){
                auto belowBoundIt = upperBoundIt;
                belowBoundIt--;
                if(connected[upperBoundIt->second].second == belowBoundIt->second){
                    p2_post1 = belowBoundIt->second;
                    p2_post2 = upperBoundIt->second;
                }
            }
        }
        
        // printf("p1 is between posts %d and %d, p2 is between posts %d and %d\n", p1_post1,p1_post2, p2_post1,p2_post2);
        if((p1_post1==p2_post1 && p1_post2 == p2_post2) || (p1_post1==p2_post2 && p1_post2 == p2_post1)){
            continue;
        }
        int leftDist = 0, rightDist=0;
        int curPost, lastPost;
        if(p1_post1 == p1_post2){
            curPost = p1_post1;
            lastPost = connected[curPost].first;
        }
        else{
            leftDist+=abs(v[p1_post1].x-p1.first) + abs(v[p1_post1].y-p1.second);
            curPost = p1_post1;
            lastPost = p1_post2;
        }
        while(curPost!=p2_post1 && curPost!=p2_post2){
            if(connected[curPost].first==lastPost){
                lastPost = curPost;
                curPost = connected[curPost].second;
                leftDist += abs(v[curPost].x - v[lastPost].x) + abs(v[curPost].y - v[lastPost].y);
            }
            else {
                lastPost = curPost;
                curPost = connected[curPost].first;
                leftDist += abs(v[curPost].x - v[lastPost].x) + abs(v[curPost].y - v[lastPost].y);
            }
            // printf("curPost = %d, lastPost = %d, leftDist = %d\n", curPost, lastPost, leftDist);
        }
        leftDist+=abs(v[curPost].x - p2.first) + abs(v[curPost].y - p2.second);
        // cout<<"final left dist = "<<leftDist<<endl;
        // cout<<"-----------------------------------------------------------------------------------------\n";

        if(p1_post1==p1_post2){
            curPost = p1_post1;
            lastPost = connected[p1_post1].second;
        }else{
            rightDist+=abs(v[p1_post2].x-p1.first) + abs(v[p1_post2].y-p1.second);
            curPost = p1_post2;
            lastPost = p1_post1;
        }
        while(curPost!=p2_post1 && curPost!=p2_post2){
            if(connected[curPost].first==lastPost){
                lastPost = curPost;
                curPost = connected[curPost].second;
                rightDist += abs(v[curPost].x - v[lastPost].x) + abs(v[curPost].y - v[lastPost].y);
            }
            else {
                lastPost = curPost;
                curPost = connected[curPost].first;
                rightDist += abs(v[curPost].x - v[lastPost].x) + abs(v[curPost].y - v[lastPost].y);
            }
        }
        rightDist+=abs(v[curPost].x - p2.first) + abs(v[curPost].y - p2.second);
        // printf("rightDist = %d, leftDist=%d\n", rightDist, leftDist);
        if(rightDist<leftDist) {
            if(p1_post1==p1_post2) lastPost = connected[p1_post1].second; 
            else lastPost = p1_post1;
            curPost = p1_post2;
            // going to post 2 first
        }
        else {
            if(p1_post1==p1_post2) lastPost = connected[p1_post1].first; 
            else lastPost = p1_post2;
            curPost = p1_post1;
        }
        // printf("curPost = %d, lastPost = %d\n", curPost, lastPost);
        while(curPost!=p2_post1 && curPost!=p2_post2){
            ans[curPost]++;
            // cout<<"adding to "<<curPost<<endl;
            if(connected[curPost].first==lastPost){
                lastPost = curPost;
                curPost = connected[curPost].second;
            }
            else {
                lastPost = curPost;
                curPost = connected[curPost].first;
            }
        }
            // cout<<"adding to "<<curPost<<endl;
        ans[curPost]++;
    }
    for(auto e: ans) cout<<e<<'\n';
}
/*
1 4
3 1
1 5
3 5
1 1
3 1 3 5
*/