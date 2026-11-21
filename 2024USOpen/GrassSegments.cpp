#include<bits/stdc++.h>
using namespace std;

map<int,int> compress;
vector<int> decompress;
map<int,int> compressW;
vector<int> decompressW;
int numCoord=0;
int numWidths=0;

struct cult{ int l, r, k,i; };

class BIT{
private: vector<int> fenwickTree;
public:
    BIT(int n):fenwickTree(n+1,0){}
    void update(int i, int addAmt=1){
        if(i<=0)return;
        while(i<fenwickTree.size()){
            fenwickTree[i]+=addAmt;
            i+=(i&(-i));
        }
    }
    int queryn(int n){
        int ans=0;
        while(n>0){
            ans+=fenwickTree[n];
            n-=(n&(-n));
        }
        return ans;
    }
    int query(int l, int r){ return queryn(r)-queryn(l-1); }
    int len(){return fenwickTree.size();}
};

class BITBIT{
private: 
    vector<BIT> fenwickTree;
    vector<vector<int>> localVals;
public:

    BITBIT(int n, vector<cult>& v):localVals(n+1)   {
        vector<set<int>> sizes(n+1);
        for(int i=0;i<v.size();i++){
            int l=v[i].l;
            while(l<(n+1)){
                sizes[l].insert(compressW[decompress[v[i].r]-decompress[v[i].l]]);
                l+=(l&(-l));
            }
        }
        for(int i=0;i<=n;i++){
            int idx=1;
            for(auto e: sizes[i]){localVals[i].push_back(e);}
            fenwickTree.emplace_back(sizes[i].size());
        }
    }

    void update(int i,int w, int addAmt=1){
        if(i<=0)return;
        while(i<fenwickTree.size()){
            int idx = lower_bound(localVals[i].begin(),localVals[i].end(),w)-localVals[i].begin() + 1;
            fenwickTree[i].update(idx,addAmt);
            i+=(i&(-i));
        }
    }
    int queryn(int n, int w){
        int ans=0;
        while(n>0){
            int idx = lower_bound(localVals[n].begin(),localVals[n].end(),w)-localVals[n].begin()+1;
            if(idx<=localVals[n].size()) ans+=fenwickTree[n].query(idx,fenwickTree[n].len()-1);
            n-=(n&(-n));
        }
        return ans;
    }
    int query(int l, int r,int w){ return queryn(r,w)-queryn(l-1,w); }
};

bool rsort(cult a,cult b){if(a.r==b.r) return a.l<b.l; return a.r>b.r;}
bool lsort(cult a,cult b){if(a.l==b.l) return a.r>b.r; return a.l<b.l;}
bool ssort(cult a,cult b){if(a.r==b.r) return a.l<b.l; return a.r<b.r;}

vector<int> solveRight(vector<cult> v){
    int n=v.size();
    vector<int> ans(n);
    sort(v.begin(),v.end(), rsort);
    BIT ft(numCoord);
    int cnt=0;
    for(int i=0;i<n;i++){
        if((i<(n-1))&&(v[i].r==v[i+1].r)){
            cnt++;
            continue;
        }else{
            cnt++;
            for(int j=0;j<cnt;j++){
                int idx=i-j,target=decompress[v[idx].r]-v[idx].k;
                auto it = compress.upper_bound(target);
                if(it==compress.begin()) { ans[v[idx].i]+=(cnt-j-1); ft.update(v[idx].l); continue; }
                it--;
                ans[v[idx].i]+=((cnt-j-1)+ft.query(1,it->second));
                ft.update(v[idx].l);
            }
            cnt=0;
        }
    }
    return ans;
}

vector<int> solveLeft(vector<cult> v){
    int n=v.size();
    vector<int> ans(n);
    sort(v.begin(),v.end(), lsort);
    BIT ft(numCoord);
    int cnt=0;
    for(int i=0;i<n;i++){
        if((i<(n-1))&&(v[i].l==v[i+1].l)){
            cnt++;
            continue;
        }else{
            cnt++;
            for(int j=0;j<cnt;j++){
                int idx=i-j,target=decompress[v[idx].l]+v[idx].k;
                auto it = compress.lower_bound(target);
                if(it==compress.end()) { ans[v[idx].i]+=(cnt-j-1); ft.update(v[idx].r); continue; }
                ans[v[idx].i]+=((cnt-j-1)+ft.query(it->second,numCoord));
                ft.update(v[idx].r);
            }
            cnt=0;
        }
    }
    return ans;
}

vector<int> solveBigger(vector<cult> v){
    int n=v.size();
    vector<int> ans(n);
    sort(v.begin(),v.end(), rsort);
    BIT ft(numCoord);
    int cnt=0;
    for(int i=0;i<n;i++){
        if((i<(n-1))&&(v[i].r==v[i+1].r)){
            cnt++;
            continue;
        }else{
            cnt++;
            for(int j=0;j<cnt;j++){
                int idx=i-j,target=decompress[v[idx].l];
                auto it = compress.upper_bound(target);
                if(it==compress.begin()) { ans[v[idx].i]+=(cnt-j-1); ft.update(v[idx].l); continue; }
                it--;
                ans[v[idx].i]+=((cnt-j-1)+ft.query(1,it->second));
                ft.update(v[idx].l);
            }
            cnt=0;
        }
    }
    return ans;
}

// vector<int> solveSmaller(vector<cult> v){
//     int n=v.size();
//     vector<int> ans(n);
    
//     sort(v.begin(),v.end(),ssort);
//     BITBIT ft(numCoord, v);

//     for(int i=0;i<n;i++){
//         int width=compressW[decompress[v[i].r]-decompress[v[i].l]];
//         auto it = compress.upper_bound(decompress[v[i].l]);
//         auto it1= compressW.lower_bound(v[i].k);
//         if(it==compress.end() || (it1==compressW.end())){ft.update(v[i].l,width); continue;}
//         ans[v[i].i]+=ft.query(it->second, numCoord, it1->second);
//         ft.update(v[i].l,width);
//     }

//     return ans;
// }
vector<int> xxx(vector<cult> v) {
    int n = v.size();
    vector<int> ans(n, 0);
    sort(v.begin(), v.end(), ssort); // sort by r asc (ties by l asc)

    // Precompute compressed widths
    vector<int> width(n);
    for (int i = 0; i < n; i++)
        width[i] = compressW[decompress[v[i].r] - decompress[v[i].l]];

    BIT ft(numWidths); // single BIT, reused across all CDQ calls

    // CDQ: for each i, count j < i with l[j] > l[i] and width[j] >= k[i]
    // j < i in r-sorted order => r[j] <= r[i]; equal-r pairs never satisfy
    // l[j] > l[i] (ssort puts smaller l first for equal r), so condition is strict.
    auto cdq = [&](auto& self, int lo, int hi) -> void {
        if (hi - lo <= 1) return;
        int mid = (lo + hi) / 2;
        self(self, lo, mid);
        self(self, mid, hi);

        // Count contributions: left half [lo,mid) -> right half [mid,hi)
        // Condition: l[left] > l[right] and width[left] >= k[right]
        vector<int> L, R;
        L.reserve(mid - lo);
        R.reserve(hi - mid);
        for (int i = lo; i < mid; i++) L.push_back(i);
        for (int i = mid; i < hi; i++) R.push_back(i);

        // Sort both by l descending for two-pointer sweep
        auto byLDesc = [&](int a, int b){ return v[a].l > v[b].l; };
        sort(L.begin(), L.end(), byLDesc);
        sort(R.begin(), R.end(), byLDesc);

        int j = 0;
        vector<int> undoList;
        for (int ri : R) {
            // Insert all left points with l > l[ri]
            while (j < (int)L.size() && v[L[j]].l > v[ri].l) {
                ft.update(width[L[j]]);
                undoList.push_back(width[L[j]]);
                j++;
            }
            // Query: how many inserted have width >= k[ri]?
            auto it = compressW.lower_bound(v[ri].k);
            if (it != compressW.end())
                ans[v[ri].i] += ft.query(it->second, numWidths);
        }
        // Undo BIT updates (O(j log n), cheap)
        for (int w : undoList) ft.update(w, -1);
    };

    cdq(cdq, 0, n);
    return ans;
}

int main(){
    int n; cin>>n;
    vector<cult> v(n);
    for(int i=0;i<n;i++){ cin>>v[i].l>>v[i].r>>v[i].k; v[i].i=i; }

    for(int i=0;i<n;i++){compress.insert({v[i].l, 0}); compress.insert({v[i].r,0});}
    for(auto& e: compress){e.second=numCoord+1; numCoord++;}
    for(int i=0;i<n;i++){v[i].l=compress[v[i].l]; v[i].r=compress[v[i].r];}
    decompress.resize(numCoord+1);
    for(auto& e:compress) decompress[e.second]=e.first;

    for(int i=0;i<n;i++){compressW.insert({decompress[v[i].r]-decompress[v[i].l], 0});}
    for(auto& e: compressW){e.second=numWidths+1; numWidths++;}
    decompressW.resize(numWidths+1);
    for(auto& e:compressW) decompressW[e.second]=e.first;
    

    vector<int> a=solveRight(v),b=solveLeft(v),c=xxx(v),d=solveBigger(v);
    for(int i=0;i<n;i++){
        cout<<a[i]+b[i]+c[i]-d[i]<<'\n';
    }
}