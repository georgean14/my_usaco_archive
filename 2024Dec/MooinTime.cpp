#include<bits/stdc++.h>
    
using namespace std;
    
using ll = long long;

int main(){
    int n,f;
    cin>>n>>f;
    string s; cin>>s;

    if(f==1){
        map<string,int> ans;
        for(int i=1;i<n-1;i++){
            if(s[i]==s[i+1]){
                for(char c='a'; c<='z';c++){
                    if(c!=s[i]){
                        string t = string(1, c)+s[i]+s[i+1];
                        ans[t]++;
                    }
                }
            }
        }
        for(int i=0;i<n-2;i++){
            if(s[i]!=s[i+1]){
                string t = string(1,s[i])+s[i+1]+s[i+1];
                ans[t]++;
            }
        }
        cout<<ans.size()<<endl;
        for(auto e : ans){
            cout<<e.first<<endl;
        }
        return 0;
    }


    map<string, vector<int>> originalMoos;
    for(int i=0;i<n-2;i++){
        string t= s.substr(i,3);
        if(t[2]==t[1] && t[1] != t[0]) originalMoos[s.substr(i, 3)].push_back(i);
    }
    // for(auto e:originalMoos){
    //     cout<<"curstring = "+e.first<<", ";
    //     for(auto ee : e.second) cout<<ee<<" ";
    //     cout<<endl;
    // }
    for(auto e:originalMoos){
        int i_i=0;
        
        // cout<<"curstring = "+e.first<<", ";
        // for(auto ee : e.second) cout<<ee<<" ";
        // cout<<endl;

        for(int i=0;i<n-2;i++){
            //cout<<"i="<<i<<endl;
            if(i_i < e.second.size() && i>=e.second[i_i]-2 && i<=e.second[i_i]+2){
                i=e.second[i_i]+2;
                i_i++;
                continue;
            }
            string temp = s.substr(i, 3);
            //printf("testing %d, temp = %s, comparing to %s\n", i,temp.c_str(), e.first.c_str());
            if(temp[0]==e.first[0] && temp[1]==e.first[1]){
                originalMoos[e.first].push_back(i);
                i+=2;
                continue;
            }else if(temp[0]==e.first[0] && temp[2]==e.first[2]){
                originalMoos[e.first].push_back(i);
                i+=2;
                continue;
            }else if(temp[1]==e.first[1] && temp[2]==e.first[2]){
                originalMoos[e.first].push_back(i);
                i+=2;
                continue;
            }
        }
    }
    int total=0;
    for(auto e: originalMoos){
        if(e.second.size()>=f){
            total++;
        }
    }
    cout<<total<<endl;
    for(auto e: originalMoos){
        if(e.second.size()>=f){
            cout<<e.first<<endl;
        }
    }
}
