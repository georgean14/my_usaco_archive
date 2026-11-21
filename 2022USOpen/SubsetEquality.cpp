#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define mp(a,b) make_pair(a,b)

string astring,bstring;
vector<int> a,b;
vector<vector<bool>> v;

int main() {
    v.resize(18);
    for(int i=0;i<18;i++) v[i].resize(18,false);
    cin>>astring>>bstring;
    for(char c : astring) a.push_back(c-'a');
    for(char c : bstring) b.push_back(c-'a');
    for(int i=0;i<18;i++){
        for(int j=0;j<18;j++){
            vector<int> ta, tb;
            for(int k=0;k<a.size();k++) if(a[k]==i || a[k]==j) ta.push_back(a[k]);
            for(int k=0;k<b.size();k++) if(b[k]==i || b[k]==j) tb.push_back(b[k]);
            if(ta==tb) v[i][j]=true;
            else v[i][j]=false;
        }
    }
    int q; cin>>q;
    for(int i=0;i<q;i++){
        string s; cin>>s;
        bool ok=true;
        for(int j=0;j<s.size();j++){
            for(int k=0;k<s.size();k++){
                if(!v[s[j]-'a'][s[k]-'a']) {
                    ok=false;
                    break;
                }
            }
            if(!ok) break;
        }
        if(ok) cout<<"Y";
        else cout<<"N";
    }

}