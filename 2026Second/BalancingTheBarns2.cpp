#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
ll dostuff(int n, vector<ll>a, vector<ll> b, ll aTarg, ll k){
    map<ll,int> counter;
    for(int i=0;i<n;i++){
        ll take = a[i]-aTarg;
        k-=take; a[i]-=take; b[i]+=take;
        if(k<0) return (INT64_MAX-1ll); // aTarg too small
        counter[b[i]]++;
    }
    auto it=counter.begin();
    int cur=counter.begin()->second;
    ll curVal = counter.begin()->first;
    it++;
    while(it!=counter.end()){
        ll diff = it->first-curVal;
        if(diff>k/cur) break;
        k-=(cur*diff);
        cur+=it->second;
        curVal=it->first;
        it++;
    }

    ll fval = curVal+(k/cur);
    return aTarg-fval;
}string toString(i128 x) {
    if (x == 0) return "0";

    bool neg = x < 0;
    if (neg) x = -x;

    string s;
    while (x > 0) {
        s += char('0' + x % 10);
        x /= 10;
    }

    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}
i128 findMin(int n, const vector<ll>& a, const vector<ll>& b, ll k) {
    const i128 LIM = 10000000000000LL;

    // Check if any aTarg in [-LIM, LIM] is feasible
    i128 need = 0;
    for (ll v : a) {
        need += max((i128)0, (i128)v - LIM);
    }

    if (need > k) return (i128)LLONG_MAX;

    i128 minB = *min_element(b.begin(), b.end());

    // Bounds for binary search on the answer
    i128 lo = -LIM - minB - k;
    i128 hi = LIM - minB;

    auto possible = [&](i128 d) -> bool {
        vector<i128> cuts;
        cuts.reserve(2 * n);

        for (int i = 0; i < n; i++) {
            i128 p = a[i];
            i128 q = (i128)b[i] + d;

            if (p <= q) {
                cuts.push_back(2 * p);
                cuts.push_back(2 * q);
            } else {
                cuts.push_back(p + q);
                cuts.push_back(p + q);
            }
        }

        // Find median breakpoint
        nth_element(cuts.begin(), cuts.begin() + n - 1, cuts.end());

        i128 m = cuts[n - 1];

        // Floor division by 2, including negative values
        i128 x = m / 2;
        if (m < 0 && m % 2 != 0) x--;

        auto cost = [&](i128 x) -> i128 {
            x = max(-LIM, min(LIM, x));

            i128 spent = 0;

            for (int i = 0; i < n; i++) {
                spent += max({
                    (i128)0,
                    (i128)a[i] - x,
                    x - d - b[i]
                });

                if (spent > k) break;
            }

            return spent;
        };

        // Check integers surrounding the median
        return min(cost(x), cost(x + 1)) <= k;
    };

    while (lo < hi) {
        i128 mid = lo + (hi - lo) / 2;

        if (possible(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }

    return lo;
}

void solve(){
    // cout<<"---------------\n";
    int n; ll k; cin>>n>>k;
    vector<ll> a(n), b(n);
    for(int i=0;i<n;i++)cin>>a[i];
    for(int i=0;i<n;i++)cin>>b[i];

    // ll ans=INT64_MAX;
    // for(ll aTarg = -100; aTarg<200; aTarg++){
    //     cout<<"aTarg = "<<aTarg<<": ";
    //     ll x =dostuff(n,a,b,aTarg,k);
    //     ans=min(ans,x);
    //     if(x==INT64_MAX) cout<<"hi\n";
    //     else if(x==INT64_MAX-1) cout<<"lo\n";
    //     else cout<<x<<'\n';
    // }
    cout << toString(findMin(n, a, b, k)) << '\n';
}
int main(){
    int t; cin>>t;
    while(t--)solve();
}