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
int n, q;
vector<int> a;
vector<int> front, back;

int main(){
    setIO();
    string temp;
    cin>>n>>q>>temp;
    for(int i=0;i<n;i++) a.push_back(temp[i]-65);

    front.resize(n);
    back.resize(n);
    back[0]=1;
    front[0]=1;

    vector<int> last;
    last.resize(26,-1);
    last[a[0]]=0;
    for(int i=1;i<n;i++){
        if(a[i]>a[i-1]) {
            front[i]=front[i-1]+1;
        }
        else if(a[i]==a[i-1]){
            front[i]=front[i-1];
        }else{
            //last time a[i] appeared is last[a[i]]
            if(last[a[i]]==-1){
                front[i]=front[i-1]+1;
            }
            else{
                int lastTimeAIAppeared = last[a[i]];
                bool b= false;
                for(int j = a[i]-1;j>=0;j--){
                    if(last[j]>lastTimeAIAppeared) {
                        b=true;
                        break;
                    }
                }
                if(b) front[i]=front[i-1]+1;
                else front[i]=front[i-1];
            }
        }
        last[a[i]] = i;
    }

    fill(last.begin(), last.end(),-1);
    reverse(a.begin(), a.end());
    last[a[0]]=0;
    for(int i=1;i<n;i++){
        if(a[i]>a[i-1]) {
            back[i]=back[i-1]+1;
        }
        else if(a[i]==a[i-1]){
            back[i]=back[i-1];
        }else{
            //last time a[i] appeared is last[a[i]]
            if(last[a[i]]==-1){
                back[i]=back[i-1]+1;
            }
            else{
                int lastTimeAIAppeared = last[a[i]];
                bool b= false;
                for(int j = a[i]-1;j>=0;j--){
                    if(last[j]>lastTimeAIAppeared) {
                        b=true;
                        break;
                    }
                }
                if(b) back[i]=back[i-1]+1;
                else back[i]=back[i-1];
            }
        }
        last[a[i]] = i;
    }
    reverse(back.begin(), back.end());
    for(int i=0;i<q;i++){
        int l,r; cin>>l>>r;
        l--; r--;
        cout<<front[l-1] + back[r+1]<<'\n';
    }
}