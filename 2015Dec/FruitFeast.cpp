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

int main(){
    setIO("feast");
    int t,a,b; cin>>t>>a>>b;
    vector<bool> v(t+1,false);
    v[0]=1;
    for(int c = 0;c<2;c++){
        for(int i=0;i<v.size();i++){
            if(v[i]){
                if(i+a < v.size()) v[i+a]=1;
                if(i+b < v.size()) v[i+b]=1;
                if(!v[i/2] &&c ==0) {
                    v[i/2]=1;
                }
            }
        }
    }
    for(int i=v.size()-1;i>=0;i--){
        if(v[i]) { cout<<i; return 0; }
    }
}