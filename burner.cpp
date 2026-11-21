#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const long long INFLL = (1LL << 60);

int mod_int(long long x, int m) {
    int r = x % m;
    if (r < 0) r += m;
    return r;
}

// Largest actual residue r <= rem such that (r - offset) mod L is good.
int prevAllowedResidue(const vector<int>& good, int L, int offset, int rem) {
    if (good.empty()) return -1;

    offset = mod_int(offset, L);

    int start = mod_int(-offset, L);              // corresponds to actual residue 0
    int finish = mod_int((long long)rem - offset, L); // corresponds to actual residue rem

    auto find_le = [&](int lo, int hi) -> int {
        auto it = upper_bound(good.begin(), good.end(), hi);
        if (it == good.begin()) return -1;
        --it;
        if (*it >= lo) return *it;
        return -1;
    };

    int g = -1;

    if (start <= finish) {
        g = find_le(start, finish);
    } else {
        // Circular arc: [start, L-1] then [0, finish].
        // [0, finish] corresponds to larger actual residues, so try it first.
        g = find_le(0, finish);
        if (g == -1) g = find_le(start, L - 1);
    }

    if (g == -1) return -1;
    return (offset + g) % L;
}

// Largest x <= T such that (x - offset) mod L is good.
long long queryMaxGood(long long T, int offset, int L, const vector<int>& good) {
    if (T < 0 || good.empty()) return -1;

    long long block = T / L;
    int rem = T % L;

    int r = prevAllowedResidue(good, L, offset, rem);
    if (r != -1) return block * L + r;

    if (block == 0) return -1;

    r = prevAllowedResidue(good, L, offset, L - 1);
    if (r == -1) return -1;

    return (block - 1) * L + r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, F;
    cin >> N >> F;

    vector<int> a(N);
    vector<vector<int>> rev(N);
    vector<int> indeg(N, 0);

    for (int i = 0; i < N; i++) {
        cin >> a[i];
        --a[i];
        rev[a[i]].push_back(i);
        indeg[a[i]]++;
    }

    vector<int> farmers(F);
    for (int i = 0; i < F; i++) {
        cin >> farmers[i];
        --farmers[i];
    }

    // Find cycle nodes using topological peeling.
    vector<char> inCycle(N, 1);
    queue<int> q;

    for (int i = 0; i < N; i++) {
        if (indeg[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        inCycle[v] = 0;

        int u = a[v];
        indeg[u]--;

        if (indeg[u] == 0) q.push(u);
    }

    vector<int> comp(N, -1), pos(N, -1), depth(N, -1), rootPos(N, -1);
    vector<vector<int>> cycles;

    for (int i = 0; i < N; i++) {
        if (inCycle[i] && comp[i] == -1) {
            int cid = cycles.size();
            vector<int> cyc;

            int v = i;
            do {
                comp[v] = cid;
                pos[v] = cyc.size();
                depth[v] = 0;
                rootPos[v] = pos[v];
                cyc.push_back(v);

                v = a[v];
            } while (v != i);

            cycles.push_back(cyc);
        }
    }

    // Assign every tree node to its cycle component.
    queue<int> bfs;

    for (auto& cyc : cycles) {
        for (int v : cyc) bfs.push(v);
    }

    while (!bfs.empty()) {
        int v = bfs.front();
        bfs.pop();

        for (int ch : rev[v]) {
            if (inCycle[ch]) continue;

            comp[ch] = comp[v];
            depth[ch] = depth[v] + 1;
            rootPos[ch] = rootPos[v];

            bfs.push(ch);
        }
    }

    // firstVisit[v] = earliest time any farmer visits v.
    vector<int> firstVisit(N, INF);
    queue<int> fq;

    for (int s : farmers) {
        firstVisit[s] = 0;
        fq.push(s);
    }

    while (!fq.empty()) {
        int v = fq.front();
        fq.pop();

        int u = a[v];

        if (firstVisit[u] == INF) {
            firstVisit[u] = firstVisit[v] + 1;
            fq.push(u);
        }
    }

    int C = cycles.size();

    vector<int> L(C);
    for (int c = 0; c < C; c++) {
        L[c] = cycles[c].size();
    }

    // A[c][h] = earliest cycle-entry time of a farmer with phase h.
    vector<vector<int>> A(C);

    for (int c = 0; c < C; c++) {
        A[c].assign(L[c], INF);
    }

    for (int s : farmers) {
        int c = comp[s];
        int len = L[c];

        int h = mod_int((long long)depth[s] - rootPos[s], len);
        A[c][h] = min(A[c][h], depth[s]);
    }

    vector<vector<int>> good(C);
    vector<vector<long long>> firstBlock(C);

    for (int c = 0; c < C; c++) {
        int len = L[c];

        for (int h = 0; h < len; h++) {
            if (A[c][h] == INF) {
                good[c].push_back(h);
            }
        }

        firstBlock[c].assign(len, INFLL);

        // No bad phases means no farmers in this component.
        if ((int)good[c].size() == len) continue;

        /*
            For a cycle start position p:

            A bad phase h blocks delays R where:
                R >= A[h]
                R ≡ p + h mod len

            For each h, the first blocked start position is:
                p ≡ A[h] - h mod len
            with blocked delay A[h].

            Then moving p -> p+1 increases the first blocked delay by 1.
            So this is a multi-source shortest path on a directed cycle.
        */

        vector<long long> src(2 * len, INFLL);
        vector<long long> scan(2 * len, INFLL);

        for (int h = 0; h < len; h++) {
            if (A[c][h] == INF) continue;

            int st = mod_int((long long)A[c][h] - h, len);

            src[st] = min(src[st], (long long)A[c][h]);
            src[st + len] = min(src[st + len], (long long)A[c][h]);
        }

        long long best = INFLL;

        for (int i = 0; i < 2 * len; i++) {
            if (best < INFLL / 2) best++;
            best = min(best, src[i]);
            scan[i] = best;
        }

        for (int p = 0; p < len; p++) {
            firstBlock[c][p] = min(scan[p], scan[p + len]);
        }
    }

    for (int b = 0; b < N; b++) {
        int c = comp[b];
        int len = L[c];

        // No farmers in this whole component.
        if ((int)good[c].size() == len) {
            cout << -2 << '\n';
            continue;
        }

        if (!inCycle[b]) {
            if (firstVisit[b] == INF) {
                // No farmer ever visits b, so Bessie can rest forever here.
                cout << -2 << '\n';
            } else if (firstVisit[b] == 0) {
                // Farmer starts here.
                cout << -1 << '\n';
            } else if (good[c].empty()) {
                // Every cycle phase is eventually occupied.
                cout << -1 << '\n';
            } else {
                /*
                    Bessie can safely build any delay R < firstVisit[b]
                    while staying at b.

                    After that, she moves forever. Need final delay phase to be good.
                */
                int offset = mod_int((long long)rootPos[b] - depth[b], len);
                long long ans = queryMaxGood((long long)firstVisit[b] - 1, offset, len, good[c]);
                cout << ans << '\n';
            }
        } else {
            if (good[c].empty()) {
                cout << -1 << '\n';
            } else {
                /*
                    Starting directly on the cycle is harder because bad phases
                    may become active while Bessie is still resting on the cycle.
                */
                int offset = pos[b];
                long long barrier = firstBlock[c][pos[b]];

                long long ans = queryMaxGood(barrier - 1, offset, len, good[c]);
                cout << ans << '\n';
            }
        }
    }

    return 0;
}