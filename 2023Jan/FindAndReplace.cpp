#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (ll)4e18;
struct e{
    char start; string ends;
    vector<ll> lens;
};
int bs(ll x, vector<ll>& v){return lower_bound(v.begin(),v.end(), x)-v.begin();}
string query(int i, ll l, ll r, int op, vector<e>& v, vector<ll>& lengths, vector<vector<int>>& last){ 
    if(i>=op){
        char c=(i-op)+'a';
        return {c};
    }
    int lo=bs(l, v[i].lens), hi = bs(r, v[i].lens);
    if(lo==hi){
        int new_i= last[v[i].ends[lo]-'a'][i];
        ll new_l, new_r;
        if(lo!=0) new_l=l-v[i].lens[lo-1];
        else new_l=l;
        if(hi!=0) new_r=r-v[i].lens[hi-1];
        else new_r=r;
        return query(new_i, new_l, new_r, op, v,lengths, last);
    }
    else{
        string ret;
        int new_i_1 = last[v[i].ends[lo]-'a'][i];
        ll new_l;
        if(lo!=0) new_l=l-v[i].lens[lo-1];
        else new_l=l;
        ll minus=0;
        if(lo!=0) minus=v[i].lens[lo-1];
        ret+=query(new_i_1, new_l, v[i].lens[lo]-minus, op,v,lengths, last);
        for(int x=lo+1;x<=hi-1;x++){
            int new_i= last[v[i].ends[x]-'a'][i];
            ret+=query(new_i, 1, v[i].lens[x]-v[i].lens[x-1], op,v,lengths, last);
        }
        int new_i_2 = last[v[i].ends[hi]-'a'][i];
        ll new_r;
        if(hi!=0) new_r=r-v[i].lens[hi-1];
        else new_r=r;
        ret+=query(new_i_2, 1, new_r, op,v,lengths, last);
        return ret;
    }
}

int main(){
    ll l,r; int op;
    cin>>l>>r>>op;
    vector<e> v;
    for(int i=0;i<op;i++){
        char c; string s; cin>>c>>s;
        v.push_back({c,s, {}});
    }
    vector<ll> lengths(26,1);
    for(int i=op-1;i>=0;i--){
        for(char c: v[i].ends){
            ll prev=v[i].lens.empty()?0:v[i].lens.back();
            __int128 nxt = (__int128)prev+lengths[c-'a'];
            v[i].lens.push_back(min((__int128)INF, nxt));
        }
        lengths[v[i].start-'a'] = v[i].lens.back();
    }

    vector<vector<int>> last(26, vector<int>(op));
    vector<int> state(26);

    for(int c=0;c<26;c++) state[c] = op+c;

    for(int i=op-1;i>=0;i--){
        for(int c=0;c<26;c++) last[c][i]=state[c];
        int x=v[i].start-'a';
        if(v[i].ends.size()==1){
            int y = v[i].ends[0]-'a';
            state[x] = state[y];
        }
        else state[x] = i;
    }

    cout<<query(0, l,r,op,v,lengths, last);
}