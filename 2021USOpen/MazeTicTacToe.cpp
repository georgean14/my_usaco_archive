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
struct TicTacToe{
    char c;
    int x,y; // tic tac toe x and y
    int posX, posY;
};
int n;
vector<vector<int>> grid; // -1 is a wall, -2 is an empty space, above 0 is tictactoe
vector<vector<bool>> visited;
vector<TicTacToe> v;

pair<int,int> bessiePos;
set<int> canGo;

set<vector<vector<char>>> validTTTboards;
vector<vector<char>> tttGrid; // '.' means empty, 'M' 'O'

bool isBoardWinning(){
    for(int i=0;i<3;i++){// checks vertical or horizontal
        if(tttGrid[i][0]=='M' && tttGrid[i][1]=='O' && tttGrid[i][2]=='O') return true;
        if(tttGrid[i][0]=='O' && tttGrid[i][1]=='O' && tttGrid[i][2]=='M') return true;
        if(tttGrid[0][i]=='M' && tttGrid[1][i]=='O' && tttGrid[2][i]=='O') return true;
        if(tttGrid[0][i]=='O' && tttGrid[1][i]=='O' && tttGrid[2][i]=='M') return true;
    }
    if(tttGrid[0][0]=='M' && tttGrid[1][1]=='O' && tttGrid[2][2]=='O') return true;
    if(tttGrid[0][0]=='O' && tttGrid[1][1]=='O' && tttGrid[2][2]=='M') return true;
    if(tttGrid[2][0]=='M' && tttGrid[1][1]=='O' && tttGrid[0][2]=='O') return true;
    if(tttGrid[2][0]=='O' && tttGrid[1][1]=='O' && tttGrid[0][2]=='M') return true;
    return false;
}

void clearVisited(){
    for(int i=0;i<visited.size();i++){
        for(int j=0;j<visited.size();j++){
            visited[i][j]=false;
        }
    }
}

void floodfill(pair<int,int> pos){
    // printf("cur pos: (%d,%d)\n", pos.first,pos.second);
    if(visited[pos.first][pos.second] || grid[pos.first][pos.second]==-1){
        return; //visited or hit a wall
    }
    visited[pos.first][pos.second]=true;
    if(grid[pos.first][pos.second]>=0){
        canGo.insert(grid[pos.first][pos.second]);
        return;
    }
    floodfill(mp(pos.first,pos.second-1));
    floodfill(mp(pos.first,pos.second+1));
    floodfill(mp(pos.first-1,pos.second));
    floodfill(mp(pos.first+1,pos.second));
}

void doStuff(){
    // cout<<"TICTACTOE BOARD:\n";
    // for(int i=0;i<3;i++){
    //     for(int j=0;j<3;j++) cout<<tttGrid[i][j];
    //     cout<<endl;
    // }
    if(isBoardWinning()){
        validTTTboards.insert(tttGrid);
        // cout<<"won?\n";
        return;
    }
    canGo.clear();
    clearVisited();

    floodfill(bessiePos);
    set<int> canGoCur = canGo;
    for(auto i: canGoCur){
        char prev = tttGrid[v[i].x][v[i].y];
        if(tttGrid[v[i].x][v[i].y]=='.') tttGrid[v[i].x][v[i].y] = v[i].c;
        grid[v[i].posX][v[i].posY] = -2;
        doStuff();
        tttGrid[v[i].x][v[i].y] = prev;
        grid[v[i].posX][v[i].posY] = i;
    }
}

int main(){
    setIO();
    cin>>n;
    grid.resize(n);
    visited.resize(n);
    int cur=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            char a,b,c; cin>>a>>b>>c;
            if(a=='#') grid[i].push_back(-1);
            else if(a=='.') grid[i].push_back(-2);
            else if(a=='B') {
                grid[i].push_back(-2);
                bessiePos = mp(i,j);
            }
            else {
                grid[i].push_back(cur);
                cur++;
                v.push_back({a, b-'0'-1, c-'0'-1, i,j});
            }
            visited[i].push_back(false);
        }
    }
    tttGrid.resize(3);
    for(int i=0;i<3;i++)for(int j=0;j<3;j++) tttGrid[i].push_back('.');

    doStuff();

    cout<<validTTTboards.size();
    
}