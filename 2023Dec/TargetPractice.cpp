#include<bits/stdc++.h>

using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

void insertMap(map<int,int>& hits, int key){
    if(hits.find(key)==hits.end()) hits[key]=1;
    else hits[key]++;
}

void eraseMap(map<int,int>& hits, int key){
    if(hits.find(key)==hits.end()) return;
    if(hits[key]==1) hits.erase(key);
    else hits[key]--;
}

int main(){
    int t, c;
    cin>>t>>c;
    unordered_set<int> targets, firePos;
    for(int i=0;i<t;i++) {
        int x; cin>>x;
        targets.insert(x);
    }
    map<int,int> hits, originalHits;

    vector<int> pos{0}; // 1-indexed
    vector<char> commands;
    for(int i=0;i<c;i++){
        char command; cin>>command;
        if(command=='R') pos.push_back(pos[i]+1);
        if(command=='L') pos.push_back(pos[i]-1);
        if(command=='F') {
            firePos.insert(pos[i]);
            pos.push_back(pos[i]);
            if(targets.find(pos[i+1])!=targets.end()) insertMap(hits, pos[i+1]);
            if(targets.find(pos[i+1])!=targets.end()) insertMap(originalHits, pos[i+1]);
        }
        commands.push_back(command);
    }

    int ans=hits.size();

    // convert R to L
    for(int i=commands.size()-1;i>=0;i--){
        int curPos = pos[i+1];
        if(commands[i]=='F'){
            eraseMap(hits, curPos);
            if(targets.find(curPos-2)!=targets.end()) insertMap(hits, curPos-2);
        }
        if(commands[i]=='R'){
            ans = max(ans, (int)hits.size());
        }
    }
    hits = originalHits;
    //convert R to F
    for(int i=commands.size()-1;i>=0;i--){
        int curPos = pos[i+1];
        if(commands[i]=='F'){
            eraseMap(hits, curPos);
            if(targets.find(curPos-1)!=targets.end()) insertMap(hits, curPos-1);
        }
        if(commands[i]=='R'){
            insertMap(hits, pos[i]);
            ans = max(ans, (int)hits.size());
            eraseMap(hits, pos[i]);
        }
    }
    hits = originalHits;
    // convert L to R
    for(int i=commands.size()-1;i>=0;i--){
        int curPos = pos[i+1];
        if(commands[i]=='F'){
            eraseMap(hits, curPos);
            if(targets.find(curPos+2)!=targets.end()) insertMap(hits, curPos+2);
        }
        if(commands[i]=='L'){
            ans = max(ans, (int)hits.size());
        }
    }
    hits = originalHits;
    // convert L to F
    for(int i=commands.size()-1;i>=0;i--){
        int curPos = pos[i+1];
        if(commands[i]=='F'){
            eraseMap(hits, curPos);
            if(targets.find(curPos+1)!=targets.end()) insertMap(hits, curPos+1);
        }
        if(commands[i]=='L'){
            insertMap(hits, pos[i]);
            ans = max(ans, (int)hits.size());
            eraseMap(hits, pos[i]);
        }
    }
    
    //SOMETHING IS WRONG WITH THE BELOW TWO CONVERTING F TO SOMETHIGN ELSE
    hits = originalHits;
    //convert F to R
    for(int i=commands.size()-1;i>=0;i--){
        int curPos = pos[i+1];
        if(commands[i]=='F'){
            eraseMap(hits, curPos);
            ans = max(ans, (int)hits.size());
            if(targets.find(curPos+1)!=targets.end()) insertMap(hits, curPos+1);
        }
    }
    hits = originalHits;
    //convert F to L
    for(int i=commands.size()-1;i>=0;i--){
        int curPos = pos[i+1];
        if(commands[i]=='F'){
            eraseMap(hits, curPos);
            ans = max(ans, (int)hits.size());
            if(targets.find(curPos-1)!=targets.end()) insertMap(hits, curPos-1);
        }
    }
    cout<<ans;
}