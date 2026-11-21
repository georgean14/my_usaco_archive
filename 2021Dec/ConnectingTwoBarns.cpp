#include<bits/stdc++.h>
using namespace std;
const int MN= (int)(1e5) + 1;
vector<vector<int>> adj(MN);
vector<bool> visited(MN);
set<int> temp;
void openIOfiles(const string& s) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w+", stdout);
}
int task(const set<int>& a, const set<int>& b){
    int closest=MN;
    for(int e1:a) {
        auto after = b.lower_bound(e1);
        if (after==b.end()){
            after--;
            closest=min(closest, abs(e1-*(after)));
        } else if(after==b.begin()){
            closest=min(closest, abs(e1-*after));
        } else{
            closest=min(closest, abs(e1-*after));
            after--;
            closest=min(closest, abs(e1-*(after)));
        }
    }
    return (closest);
}
long int totask(const set<int>& a, const set<int>& b){
    if(a.size()>b.size()){
        return pow(task(b,a), 2);
    }else{
        return pow(task(a,b), 2);
    }
}
void bfs(int i){
    temp.clear();
    queue<int> q;
    q.push(i);
    temp.insert(i);
    visited[i]=true;
    while(!q.empty()){
        queue<int> cq=q;
        int v=q.front();
        q.pop();
        for(int e : adj[v]){
            if(!visited[e]){
                visited[e]=true;
                temp.insert(e);
                q.push(e);
            }
        }
    }
}
int main(int argc, char** argv){
    if (argc==2) {
        openIOfiles(argv[1]);
    }
    int t;
    cin>>t;
    int n,m;
    vector<int> ph;
    vector<long int> ans;
    for(int i=0;i<t;i++){
        unordered_map<int,set<int>> groups;
        fill(adj.begin(),adj.end(),ph);
        fill(visited.begin(),visited.end(),0);
        cin>>n>>m;
        for(int j=0;j<m;j++){
            int a,b;
            cin>>a>>b;
            a--; b--;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        int keyForLast=-1;
        for(int k=0; k < n; k++){
            if(!visited[k]) {
                bfs(k);
                groups[k] = temp;
                if(visited[n-1] && keyForLast==-1){
                    keyForLast=k;
                }
            }
        }
        if(keyForLast==0){
            ans.push_back(0);
            continue;
        }
        long int money=totask(groups[0],groups[keyForLast]);
        for(auto&[k,v] : groups){
            if(k==0 || k==keyForLast){
                continue;
            }
            long int tempMoney=totask(groups[0],groups[k]) + 
            totask(groups[k],groups[keyForLast]);
            money=min(tempMoney,money);
        }
        ans.push_back(money);
    }
    for(long int e : ans){
        cout<<e<<endl;
    }
    return 0;
}