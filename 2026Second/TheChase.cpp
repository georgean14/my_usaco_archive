#include<bits/stdc++.h>
using namespace std;

vector<bool> vis, isFarmer;
vector<int> nxt,farmers,ans,closestFarmer,dist;
vector<vector<int>> bck;
struct le{ int node; bool farmer; int time;};
struct leafe{int node, d, root;};
const int INF = 1e9;

int negmod(int x, int mod){ return ((x%mod)+mod)%mod;}
int getLoop(int x){
    int a=nxt[x],b=nxt[nxt[x]];
    while(a!=b){a=nxt[a]; b=nxt[nxt[b]];}
    return a;
}

int querytree(int n, int l, int r){
    int i = r%n;
    if(dist[i]==-1||dist[i]>r-l){return -1;}
    return r-dist[i];
}

void qeurycircle(int n, vector<le>& loop) {
    map<int, vector<int>> m;
    for(int i=0;i<loop.size();i++){
        m[(i+loop[i].time)%n].push_back(loop[i].time);
    }
    int best=INF;
    for(int i=0;i<2*n;i++){
        best++;
        for(auto e: m[negmod(i-n,n)]){
            best=min(best, e);
        }
        // printf("i=%d, loop[i].node=%d, best=%d\n",negmod(i-n,n),loop[negmod(i-n,n)].node, best);
        ans[loop[negmod(i-n,n)].node]=best-1;
        if(best==INF) ans[loop[negmod(i-n,n)].node]=-2;
    }
}


void solve(int x){
    x=getLoop(x);
    vector<le> loop{{x, isFarmer[x], isFarmer[x]?0:INF}};
    int xx=nxt[x];
    while(xx!=x) { loop.push_back({xx,isFarmer[xx], isFarmer[xx]?0:INF});xx = nxt[xx]; }

    vector<vector<leafe>> leaves;

    for(int i=0;i<loop.size();i++){
        vector<leafe> tleaves;
        // cout<<"loop[i].node= "<<loop[i].node<<": ";
        vis[loop[i].node]=true;
        queue<pair<int,int>> q;
        for(auto e: bck[loop[i].node]){
            if((i>0 && (e!=loop[i-1].node)) || (i==0 && (e!=loop.back().node))) q.push({e,1});
        }
        while(!q.empty()){
            // cout<<"{ " <<q.front().first<<", "<<q.front().second<<" } ";
            int x = q.front().first,d=q.front().second; q.pop();
            vis[x]=true;
            if(isFarmer[x]){
                int ii =negmod(i-d, loop.size());
                loop[ii].farmer=true;
                loop[ii].time=min(loop[ii].time, d);
            }
            for(auto e: bck[x]) q.push({e, d+1});
            if(bck[x].size()==0)tleaves.push_back({x,d,i});
        }
        leaves.push_back(tleaves);
        // cout<<'\n';
    }

    // for(auto e: loop){
    //     cout<<e.node<<", is it a farmer?: "<<e.farmer<<", if so time?: "<<e.time<<'\n';
    // }

    // for(auto e: leaves){
    //     cout<<"{ ";
    //     for(auto ee : e)cout<<ee.node<<" ";
    //     cout<<"}\n";
    // }

    int last=-1;
    for(int i=0;i<2*loop.size();i++){
        if(!loop[i%loop.size()].farmer) last=i;
        if(i>=loop.size() && last!=-1) dist[i-loop.size()]=i-last;
    }

    for(vector<leafe> leafs : leaves){
        priority_queue<pair<int,pair<int,int>>>pq;
        for(leafe e: leafs) pq.push({e.d,{e.node,e.root}});
        while(!pq.empty()){
            int x=pq.top().second.first, d=pq.top().first; int root = pq.top().second.second; pq.pop();
            // printf("x= %d, d= %d\n", x,d);
            if(isFarmer[x]) { closestFarmer[x]=0;  ans[x]=-1;}
            if(closestFarmer[x]==INF) ans[x]=-2;

            if(closestFarmer[x]!=INF) {
                // enter time from {negmod(i-d, loop.size()) , negmod(i-(d+closestFarmer-1), loop.size()) } inclusive
                int l=negmod(root-d, loop.size()), r=negmod(root-(d+closestFarmer[x]-1), loop.size());
                // cout<<"here, query from "<<l<<" to "<<r<<'\n';

                int z= querytree(loop.size(), l,r);
                if(z==-1) ans[x]=-1;
                else ans[x]=z-l;

                closestFarmer[nxt[x]]=min(closestFarmer[nxt[x]], closestFarmer[x]+1);
            }
            if(nxt[x]!=loop[root].node) pq.push({d-1, {nxt[x], root}});
        }
    }

    qeurycircle(loop.size(), loop);
}

int main(){
    int n,f; cin>>n>>f;
    nxt.resize(n); farmers.resize(f); bck.resize(n); vis.resize(n,0); isFarmer.resize(n,0); ans.resize(n,-999); closestFarmer.resize(n,INF);dist.resize(n,-1);
    for(int i=0;i<n;i++){ cin>>nxt[i];nxt[i]--;}
    for(int i=0;i<f;i++){ cin>>farmers[i]; isFarmer[farmers[i]-1]=1; }
    for(int i=0;i<n;i++) bck[nxt[i]].push_back(i);

    // for(int i=0;i<n;i++){
    //     cout<<"bck["<<i<<"]: ";
    //     for(auto e: bck[i])cout<<e<<" ";cout<<'\n';
    // }
    
    for(int i=0;i<n;i++){
        
        if(!vis[i]) {
            // cout<<"--------------solving "<<i<<"--------------\n";
            solve(i);
        }
    }

    for(auto e: ans)cout<<e<<"\n";
}