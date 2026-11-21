#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll solve(string s1, string s2,int k){
    int n=s1.size();
    ll ans=0;
    bool f=false;
    for(int i=0;i<n;i++){
        if(s2[i]=='1'){f=true; break;}
        if(s1[i]=='1')break;
    }
    if(f)swap(s1,s2);

    for(int modk=0;modk<k;modk++){
        vector<ll> t1,t2;
        for(int i=modk;i<n;i+=k){
            if(s1[i]=='1')t1.push_back(i);
            if(s2[i]=='1')t2.push_back(i);
        }
        for(int i=0;i<min(t1.size(),t2.size());i++){
            s1[t1[i]]='0'; s2[t2[i]]='0';
            ans+=((abs(t2[i]-t1[i]))/k);
        }
    }

    vector<ll> v1,v2; 
    for(int i=0;i<s1.size();i++)if(s1[i]=='1')v1.push_back(i);
    for(int i=0;i<s2.size();i++)if(s2[i]=='1')v2.push_back(i);
    for(int i=0;i<v1.size();i++){ ans+=(abs(v2[i]-v1[i])+k-1)/k; }
    return ans;
}

int main(){
    int n,k,cnt1=0,cnt2=0; string s1,s2,s1cur="",s2cur="";; cin>>n>>k>>s1>>s2;
    for(int i=0;i<n;i++)if((s1[i]=='1')&&(s2[i]=='1')){s1[i]='0';s2[i]='0';}
    
    ll ans=0;
    for(int i=0;i<n;i++){
        if(s1[i]=='1')cnt1++;
        if(s2[i]=='1')cnt2++;
        s1cur.push_back(s1[i]);
        s2cur.push_back(s2[i]);
        if((cnt1==cnt2)&&(cnt1!=0)){
            // cout<<"---------\n";
            // cout<<"solving with "<<s1cur<<" and "<<s2cur<<'\n';
            ans+=solve(s1cur,s2cur,k);
            s1cur="";s2cur="";
            cnt1=0; cnt2=0; 
        }
    }

    cout<<ans<<'\n';
}