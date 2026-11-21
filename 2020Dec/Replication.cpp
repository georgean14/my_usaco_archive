#include<bits/stdc++.h>
using namespace std;
int main(){
    int n, d; cin>>n>>d;
    vector<vector<char>> v(n,vector<char>(n));
    vector<vector<int>> minspan(n,vector<int>(n,1e9));
    vector<vector<int>> closest(n, vector<int>(n,-1));
    queue<pair<pair<int,int>,int>> _q;
    map<pair<int,int>, bool> _vis;
    queue<pair<pair<int,int>,int>> q;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>v[i][j];
            if(v[i][j] == '#') {
                closest[i][j]=0;
                _q.push({{i,j},0});
                _vis[{i,j}] = true;
            }else{
                _vis[{i,j}]=false;
            }
            if(v[i][j]=='S'){
                q.push({{i,j},1});
                minspan[i][j]=1;
            }
        }
    }
    while(!_q.empty()){
        pair<int,int> p = _q.front().first;
        int c = _q.front().second;
        _q.pop();
        if(p.second+1<n && !_vis[{p.first, p.second+1}]){
            _vis[{p.first, p.second+1}]=true;
            closest[p.first][p.second+1]=c+1;
            _q.push({{p.first, p.second+1}, c+1});
        }

        if(p.second-1>=0 && !_vis[{p.first, p.second-1}]){
            _vis[{p.first, p.second-1}]=true;
            closest[p.first][p.second-1]=c+1;
            _q.push({{p.first, p.second-1}, c+1});
        }

        if(p.first+1<n && !_vis[{p.first+1, p.second}]){
            _vis[{p.first+1, p.second}]=true;
            closest[p.first+1][p.second]=c+1;
            _q.push({{p.first+1, p.second}, c+1});
        }

        if(p.first-1>=0 && !_vis[{p.first-1, p.second}]){
            _vis[{p.first-1, p.second}]=true;
            closest[p.first-1][p.second]=c+1;
            _q.push({{p.first-1, p.second}, c+1});
        }
    }
    

    while(!q.empty()){
        int curSpan=q.front().second;
        pair<int,int> p = q.front().first;
        // printf("pair = (%d,%d), span = %d\n", p.first,p.second,curSpan);
        q.pop();
        queue<pair<pair<int,int>,int>> tq;
        tq.push({p,0});
        while(!tq.empty()){
            pair<int,int> tp=tq.front().first;
            int timePassed=tq.front().second;
            tq.pop();
            if(timePassed>=d) continue;
            if(tp.first+1<n && curSpan<minspan[tp.first+1][tp.second] && closest[tp.first+1][tp.second]>=curSpan){
                minspan[tp.first+1][tp.second] = curSpan; 
                tq.push({{tp.first+1, tp.second}, timePassed+1});
                if(closest[tp.first+1][tp.second]>=curSpan+1) q.push({{tp.first+1, tp.second}, curSpan+1});
            }
            if(tp.first-1>=0 && curSpan<minspan[tp.first-1][tp.second] && closest[tp.first-1][tp.second]>=curSpan){
                minspan[tp.first-1][tp.second] = curSpan; 
                tq.push({{tp.first-1, tp.second}, timePassed+1});
                if(closest[tp.first-1][tp.second]>=curSpan+1) q.push({{tp.first-1, tp.second}, curSpan+1});
            }
            if(tp.second+1<n && curSpan<minspan[tp.first][tp.second+1] && closest[tp.first][tp.second+1]>=curSpan){
                minspan[tp.first][tp.second+1] = curSpan; 
                tq.push({{tp.first, tp.second+1}, timePassed+1});
                if(closest[tp.first][tp.second+1]>=curSpan+1) q.push({{tp.first, tp.second+1}, curSpan+1});
            }
            if(tp.second-1>=0 && curSpan<minspan[tp.first][tp.second-1] && closest[tp.first][tp.second-1]>=curSpan){
                minspan[tp.first][tp.second-1] = curSpan; 
                tq.push({{tp.first, tp.second-1}, timePassed+1});
                if(closest[tp.first][tp.second-1]>=curSpan+1) q.push({{tp.first, tp.second-1}, curSpan+1});
            }
        }
    }
    vector<vector<bool>> ans(n,vector<bool>(n,false));
    queue<pair<pair<int,int>,int>> qq;
    vector<pair<int,pair<int,int>>> xx;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            // if(maxspan[i][j]>=1){
            //     xx.push_back({maxspan[i][j], {i,j}});
            // }
            if(minspan[i][j]!=1e9){
                xx.push_back({closest[i][j], {i,j}});
            }
        }
    }
    sort(xx.begin(),xx.end());
    for(int i=xx.size()-1;i>=0;i--){
        qq.push({{xx[i].second.first,xx[i].second.second}, xx[i].first});
        ans[xx[i].second.first][xx[i].second.second]=true;
    }
    // cout<<"minspan:\n";
    // for(int i=0;i<n;i++){
    //     for(int j=0;j<n;j++){
    //         if (minspan[i][j]==1e9) cout<<"x ";
    //         else cout<<closest[i][j]<<" ";
            
    //     }
    //     cout<<'\n';
    // }
    while(!qq.empty()){
        pair<int,int> p=qq.front().first;
        int left =qq.front().second;
        qq.pop();
        if(left==1) continue;
        if(p.first+1<n && !ans[p.first+1][p.second]){
            ans[p.first+1][p.second]=true;
            qq.push({{p.first+1,p.second}, left-1});
        }
        if(p.first-1>=0 && !ans[p.first-1][p.second]){
            ans[p.first-1][p.second]=true;
            qq.push({{p.first-1,p.second}, left-1});
        }
        if(p.second+1<n && !ans[p.first][p.second+1]){
            ans[p.first][p.second+1]=true;
            qq.push({{p.first,p.second+1}, left-1});
        }
        if(p.second-1>=0 && !ans[p.first][p.second-1]){
            ans[p.first][p.second-1]=true;
            qq.push({{p.first,p.second-1}, left-1});
        }
    }
    int answer=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(ans[i][j] && v[i][j]!='#') answer++;
        }
    }
    cout<<answer<<'\n';
}