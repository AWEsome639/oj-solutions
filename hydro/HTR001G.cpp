#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned int u32;
static const int MOD = 998244353;

static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

// ---------- gcd(B,k) == 1 : DP over subsets of Z_k containing 0, by decreasing size ----------
static int solve_coprime(int B, int k) {
    int cnt[32];
    int q = B / k, r0 = B % k;
    for (int t = 0; t < k; t++) cnt[t] = q + (t < r0 ? 1 : 0);
    ll invB = modpow(B, MOD - 2);

    int b = B % k;
    int L = min(k, 11);
    int hiBits = k - L;
    int loSize = 1 << L, hiSize = 1 << hiBits;
    vector<u32> tblLo(loSize, 0), tblHi(hiSize, 0);
    // permutation bit: r -> (b*r)%k
    for (int m = 1; m < loSize; m++) {
        int lb = m & -m;
        int idx = __builtin_ctz(lb);
        tblLo[m] = tblLo[m ^ lb] | (1u << ((b * idx) % k));
    }
    for (int m = 1; m < hiSize; m++) {
        int lb = m & -m;
        int idx = __builtin_ctz(lb) + L;
        tblHi[m] = tblHi[m ^ lb] | (1u << ((b * idx) % k));
    }
    u32 loMask = (u32)(loSize - 1);
    u32 fullMask = (k == 32) ? 0xffffffffu : ((1u << k) - 1);
    int totalStates = 1 << k;
    vector<u32> f(totalStates, 0);

    for (int s = k; s >= 1; s--) {
        int pc = s - 1; // choose pc bits among positions 1..k-1
        if (pc == 0) {
            u32 mask = 1;
            u32 P = tblLo[mask & loMask] | tblHi[mask >> L];
            uint64_t tot = 0;
            u32 rot = P;
            for (int t = 0; t < k; t++) {
                if (!(rot & 1u)) tot += (uint64_t)cnt[t] * f[rot | 1u];
                rot = ((rot << 1) | (rot >> (k - 1))) & fullMask;
            }
            f[mask] = (u32)((1 + (tot % MOD) * invB) % MOD);
            continue;
        }
        u32 limit = 1u << (k - 1);
        u32 sub = (1u << pc) - 1u;
        while (sub < limit) {
            u32 mask = (sub << 1) | 1u;
            u32 P = tblLo[mask & loMask] | tblHi[mask >> L];
            uint64_t tot = 0;
            u32 rot = P;
            for (int t = 0; t < k; t++) {
                if (!(rot & 1u)) tot += (uint64_t)cnt[t] * f[rot | 1u];
                rot = ((rot << 1) | (rot >> (k - 1))) & fullMask;
            }
            f[mask] = (u32)((1 + (tot % MOD) * invB) % MOD);
            // Gosper's hack
            u32 c = sub & (~sub + 1u);
            u32 r2 = sub + c;
            if (r2 >= limit) break;
            sub = (((r2 ^ sub) >> 2) / c) | r2;
        }
    }
    return (int)f[1];
}

// ---------- gcd(B,k) > 1 : reduced automaton on subsets of Z_{k'} containing 0 ----------
static int solve_general(int B, int k) {
    int g = std::__gcd(B, k);
    int kp = k / g;
    int b = (B / g) % kp;
    int cnt[32];
    int q = B / k, r0 = B % k;
    for (int t = 0; t < k; t++) cnt[t] = q + (t < r0 ? 1 : 0);
    ll invB = modpow(B, MOD - 2);

    int N = 1 << (kp - 1);
    // state index i in [0,N): mask = (i<<1)|1
    vector<vector<pair<int, int> > > adj(N); // (target, weight count mod MOD)
    for (int i = 0; i < N; i++) {
        int R = (i << 1) | 1;
        vector<pair<int, int> > list;
        for (int t = 0; t < k; t++) {
            int w = cnt[t];
            if (!w) continue;
            bool term = false;
            int img = 0;
            int x = R;
            while (x) {
                int lb = x & -x;
                int r = __builtin_ctz(lb);
                x ^= lb;
                int val = (t + g * ((b * r) % kp)) % k;
                if (val == 0) { term = true; break; }
                img |= 1 << (val % kp);
            }
            if (term) continue;
            int R2 = img | 1;
            int j = R2 >> 1;
            bool found = false;
            for (size_t z = 0; z < list.size(); z++) {
                if (list[z].first == j) { list[z].second += w; found = true; break; }
            }
            if (!found) list.push_back(make_pair(j, w % MOD));
        }
        adj[i] = list;
    }

    // Kosaraju SCC
    vector<vector<int> > gr(N), rg(N);
    for (int i = 0; i < N; i++) {
        for (size_t z = 0; z < adj[i].size(); z++) {
            int j = adj[i][z].first;
            gr[i].push_back(j);
            rg[j].push_back(i);
        }
    }
    vector<char> vis(N, 0);
    vector<int> order;
    order.reserve(N);
    for (int s = 0; s < N; s++) {
        if (vis[s]) continue;
        vector<pair<int, int> > st;
        st.push_back(make_pair(s, 0));
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.back().first;
            int& idx = st.back().second;
            if (idx < (int)gr[u].size()) {
                int v = gr[u][idx++];
                if (!vis[v]) { vis[v] = 1; st.push_back(make_pair(v, 0)); }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    vector<int> comp(N, -1);
    int nComp = 0;
    vector<vector<int> > compNodes;
    for (int oi = N - 1; oi >= 0; oi--) {
        int s = order[oi];
        if (comp[s] != -1) continue;
        compNodes.push_back(vector<int>());
        vector<int> st;
        st.push_back(s);
        comp[s] = nComp;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            compNodes[nComp].push_back(u);
            for (size_t z = 0; z < rg[u].size(); z++) {
                int v = rg[u][z];
                if (comp[v] == -1) { comp[v] = nComp; st.push_back(v); }
            }
        }
        nComp++;
    }
    // condensation edges
    vector<vector<int> > cg(nComp);
    {
        vector<set<int> > tmp(nComp);
        for (int u = 0; u < N; u++) {
            for (size_t z = 0; z < adj[u].size(); z++) {
                int v = adj[u][z].first;
                if (comp[u] != comp[v]) tmp[comp[u]].insert(comp[v]);
            }
        }
        for (int c = 0; c < nComp; c++) for (set<int>::iterator it = tmp[c].begin(); it != tmp[c].end(); ++it) cg[c].push_back(*it);
    }
    vector<ll> f(N, 0);
    vector<char> done(nComp, 0);
    // recursive solve of component (depth <= nComp <= 1024 safe)
    function<void(int)> solveComp = [&](int c) {
        if (done[c]) return;
        done[c] = 1;
        for (size_t z = 0; z < cg[c].size(); z++) solveComp(cg[c][z]);
        const vector<int>& nodes = compNodes[c];
        int m = (int)nodes.size();
        vector<int> loc(N, -1);
        for (int i = 0; i < m; i++) loc[nodes[i]] = i;
        vector<vector<ll> > A(m, vector<ll>(m + 1, 0));
        for (int i = 0; i < m; i++) {
            int u = nodes[i];
            A[i][i] = 1;
            ll rhs = 1;
            for (size_t z = 0; z < adj[u].size(); z++) {
                int v = adj[u][z].first;
                ll w = adj[u][z].second;
                ll cw = w * invB % MOD;
                if (comp[v] == c) {
                    int j = loc[v];
                    A[i][j] = (A[i][j] - cw) % MOD;
                } else {
                    rhs = (rhs + cw * f[v]) % MOD;
                }
            }
            A[i][i] = (A[i][i] % MOD + MOD) % MOD;
            A[i][m] = (rhs % MOD + MOD) % MOD;
        }
        // Gauss-Jordan mod MOD
        for (int col = 0; col < m; col++) {
            int piv = -1;
            for (int r = col; r < m; r++) {
                if (A[r][col] % MOD != 0) { piv = r; break; }
            }
            if (piv < 0) continue; // should not happen
            if (piv != col) swap(A[piv], A[col]);
            ll inv = modpow((A[col][col] % MOD + MOD) % MOD, MOD - 2);
            for (int c2 = col; c2 <= m; c2++) A[col][c2] = A[col][c2] * inv % MOD;
            for (int r = 0; r < m; r++) {
                if (r == col) continue;
                ll fac = (A[r][col] % MOD + MOD) % MOD;
                if (!fac) continue;
                for (int c2 = col; c2 <= m; c2++) {
                    A[r][c2] = (A[r][c2] - fac * A[col][c2]) % MOD;
                }
            }
        }
        for (int i = 0; i < m; i++) {
            f[nodes[i]] = (A[i][m] % MOD + MOD) % MOD;
        }
    };
    solveComp(comp[0]);
    return (int)((f[0] % MOD + MOD) % MOD);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int B, k;
        scanf("%d %d", &B, &k);
        int ans;
        if (k == 1) ans = 1;
        else if (std::__gcd(B, k) == 1) ans = solve_coprime(B, k);
        else ans = solve_general(B, k);
        printf("%d\n", ans % MOD);
    }
    return 0;
}
