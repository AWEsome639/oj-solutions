#include <bits/stdc++.h>
using namespace std;

typedef unsigned int u32;
typedef unsigned long long u64;

static const u32 MOD = 998244353;

static inline u32 pw(u32 a, long long b) {
    u64 r = 1, x = a;
    while (b) {
        if (b & 1) r = r * x % MOD;
        x = x * x % MOD;
        b >>= 1;
    }
    return (u32)r;
}

int main() {
    int T, m, k;
    if (scanf("%d %d %d", &T, &m, &k) != 3) return 0;

    // -------- enumerate reachable states --------
    map<vector<int>, int> id;
    vector<vector<int>> states;
    vector<int> init(m, 0);
    init[m - 1] = 1;
    id[init] = 0;
    states.push_back(init);
    for (size_t head = 0; head < states.size(); ++head) {
        vector<int> c = states[head];
        int S = 0;
        for (int x : c) S += x;
        for (int j = 0; j < m; ++j) {
            if (c[j] == 0) continue;
            vector<int> nc = c;
            nc[j]--;
            if (j > 0) {
                nc[j - 1]++;
                if (S < k) nc[m - 1]++;
            }
            if (!id.count(nc)) {
                id[nc] = (int)states.size();
                states.push_back(nc);
            }
        }
    }

    int S = (int)states.size();
    int D = S + 1;
    // transition matrix: E_t[u] = r[u] + sum_v M[u][v] * E_{t-1}[v]
    vector<u32> base((size_t)D * D, 0);
    u32* M = base.data();
    for (int u = 0; u < S; ++u) {
        const vector<int>& c = states[u];
        int tot = 0;
        for (int x : c) tot += x;
        u32 inv = pw(tot + 1, MOD - 2);
        M[(size_t)u * D + u] = (M[(size_t)u * D + u] + inv) % MOD; // boss attacked: state stays, reward 1
        M[(size_t)u * D + S] = inv;                                  // expected immediate damage
        for (int j = 0; j < m; ++j) {
            if (c[j] == 0) continue;
            vector<int> nc = c;
            nc[j]--;
            if (j > 0) {
                nc[j - 1]++;
                if (tot < k) nc[m - 1]++;
            }
            int v = id[nc];
            u32 p = (u32)((u64)c[j] * inv % MOD);
            M[(size_t)u * D + v] = (M[(size_t)u * D + v] + p) % MOD;
        }
    }
    M[(size_t)S * D + S] = 1;

    // -------- precompute powers B^(2^i) --------
    const int LOG = 60;
    vector<vector<u32>> P;
    P.reserve(LOG);
    P.push_back(base);
    vector<u64> acc(D);
    for (int b = 1; b < LOG; ++b) {
        const vector<u32>& A = P[b - 1];
        vector<u32> C((size_t)D * D);
        for (int i = 0; i < D; ++i) {
            for (int j = 0; j < D; ++j) acc[j] = 0;
            const u32* Ai = &A[(size_t)i * D];
            for (int t = 0; t < D; ++t) {
                u32 a = Ai[t];
                if (a) {
                    const u32* Bt = &A[(size_t)t * D];
                    for (int j = 0; j < D; ++j) acc[j] += (u64)a * Bt[j];
                }
                if ((t & 7) == 7) {
                    for (int j = 0; j < D; ++j) acc[j] %= MOD;
                }
            }
            u32* Ci = &C[(size_t)i * D];
            for (int j = 0; j < D; ++j) Ci[j] = (u32)(acc[j] % MOD);
        }
        P.push_back(C);
    }

    // -------- answer queries --------
    vector<u32> v(D), nv(D);
    // cache repeated n
    map<long long, u32> memo;
    while (T--) {
        long long n;
        scanf("%lld", &n);
        map<long long, u32>::iterator it = memo.find(n);
        if (it != memo.end()) { printf("%u\n", it->second); continue; }
        for (int i = 0; i < D; ++i) v[i] = 0;
        v[0] = 1;
        for (int b = 0; b < LOG; ++b) {
            if ((n >> b) & 1LL) {
                const u32* A = P[b].data();
                for (int j = 0; j < D; ++j) acc[j] = 0;
                for (int i = 0; i < D; ++i) {
                    u32 a = v[i];
                    if (a) {
                        const u32* Ai = A + (size_t)i * D;
                        for (int j = 0; j < D; ++j) acc[j] += (u64)a * Ai[j];
                    }
                    if ((i & 7) == 7) {
                        for (int j = 0; j < D; ++j) acc[j] %= MOD;
                    }
                }
                for (int j = 0; j < D; ++j) nv[j] = (u32)(acc[j] % MOD);
                v.swap(nv);
            }
        }
        u32 ans = v[S];
        memo[n] = ans;
        printf("%u\n", ans);
    }
    return 0;
}
