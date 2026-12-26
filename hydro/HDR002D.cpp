#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;

static inline ll modpow(ll a, ll e) {
    a %= MOD; if (a < 0) a += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
static inline ll C2(ll x) { return x * (x - 1) / 2; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int> > g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v; scanf("%d %d", &u, &v);
        --u; --v;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<int> a(n);
    int maxA = 1;
    for (int i = 0; i < n; i++) { scanf("%d", &a[i]); if (a[i] > maxA) maxA = a[i]; }

    // DFS preorder, parent, depth
    vector<int> parent(n, -1), depth(n, 0), order;
    order.reserve(n);
    {
        vector<int> st;
        st.reserve(n);
        st.push_back(0);
        parent[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            order.push_back(u);
            for (size_t z = 0; z < g[u].size(); z++) {
                int v = g[u][z];
                if (v == parent[u]) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                st.push_back(v);
            }
        }
    }
    vector<int> tin(n);
    for (int i = 0; i < n; i++) tin[order[i]] = i;
    vector<int> sz(n, 1), heavy(n, -1);
    for (int i = n - 1; i >= 1; i--) {
        int u = order[i];
        int p = parent[u];
        sz[p] += sz[u];
        if (heavy[p] == -1 || sz[u] > sz[heavy[p]]) heavy[p] = u;
    }
    vector<int> top(n);
    top[0] = 0;
    for (int i = 1; i < n; i++) {
        int u = order[i];
        int p = parent[u];
        top[u] = (heavy[p] == u) ? top[p] : u;
    }
    auto lca = [&](int u, int v) -> int {
        while (top[u] != top[v]) {
            if (depth[top[u]] > depth[top[v]]) u = parent[top[u]];
            else v = parent[top[v]];
        }
        return depth[u] < depth[v] ? u : v;
    };
    auto getChild = [&](int p, int v) -> int {
        // p is strict ancestor of v; return child of p on path to v
        while (top[v] != top[p]) {
            if (parent[top[v]] == p) return top[v];
            v = parent[top[v]];
        }
        return heavy[p];
    };

    vector<ll> childPairSum(n, 0);
    for (int v = 1; v < n; v++) childPairSum[parent[v]] += C2(sz[v]);
    ll totalPairs = C2(n);
    vector<ll> through(n);
    for (int i = 0; i < n; i++) through[i] = totalPairs - C2(n - sz[i]) - childPairSum[i];

    // SPF sieve
    vector<int> spf(maxA + 1, 0);
    for (int i = 2; i <= maxA; i++) {
        if (spf[i] == 0) {
            for (int j = i; j <= maxA; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }
    ll ans = 1;
    int parity = 0;
    vector<unsigned long long> occ; // key = prime * (n+1) + tin
    occ.reserve((size_t)n * 4);
    unsigned long long baseKey = (unsigned long long)(n + 1);
    for (int t = 0; t < n; t++) {
        int u = order[t];
        int x = a[u];
        if (through[u] > 0 && x > 1) ans = ans * modpow(x, through[u]) % MOD;
        int om = 0;
        while (x > 1) {
            int p = spf[x];
            occ.push_back((unsigned long long)p * baseKey + (unsigned long long)t);
            while (x % p == 0) { x /= p; om++; }
        }
        if ((om & 1) && (through[u] & 1)) parity ^= 1;
    }
    sort(occ.begin(), occ.end());

    vector<char> mark(n, 0);
    vector<ll> down(n, 0), mval(n, 0);
    vector<int> stk(2 * n + 5);
    size_t pos = 0;
    size_t m = occ.size();
    while (pos < m) {
        int p = (int)(occ[pos] / baseKey);
        // S nodes are in tin order because key sorts by tin within p
        // mark them and collect into a temp range in occ itself
        size_t start = pos;
        while (pos < m && (int)(occ[pos] / baseKey) == p) {
            int t = (int)(occ[pos] % baseKey);
            int u = order[t];
            mark[u] = 1;
            pos++;
        }
        ll G = 0;
        int tp = 0;
        auto initNode = [&](int v) {
            if (mark[v]) mval[v] = 0;
            else down[v] = sz[v];
        };
        auto finalize = [&](int x, int par) {
            if (mark[x]) G += childPairSum[x] + mval[x];
            if (par != -1) {
                int cd = getChild(par, x);
                ll internal = (ll)sz[cd] - sz[x];
                ll c2c = C2(sz[cd]);
                if (mark[par]) {
                    ll comp = mark[x] ? C2(internal) : C2(internal + down[x]);
                    mval[par] += comp - c2c;
                } else {
                    down[par] -= sz[x];
                    if (!mark[x]) down[par] += down[x];
                }
            }
        };
        // stack starts with root 0
        stk[tp++] = 0;
        initNode(0);
        for (size_t z = start; z < pos; z++) {
            int u = order[(int)(occ[z] % baseKey)];
            if (u == 0) continue;
            int v = lca(u, stk[tp - 1]);
            while (tp > 1 && depth[stk[tp - 2]] >= depth[v]) {
                int x = stk[tp - 1];
                tp--;
                finalize(x, stk[tp - 1]);
            }
            if (depth[stk[tp - 1]] > depth[v]) {
                int x = stk[tp - 1];
                tp--;
                initNode(v);
                finalize(x, v);
                stk[tp++] = v;
            }
            if (depth[stk[tp - 1]] < depth[v]) {
                initNode(v);
                stk[tp++] = v;
            }
            initNode(u);
            stk[tp++] = u;
        }
        while (tp > 1) {
            int x = stk[tp - 1];
            tp--;
            finalize(x, stk[tp - 1]);
        }
        finalize(0, -1);
        if (!mark[0]) G += C2(down[0]);
        ll Cp = totalPairs - G;
        if (Cp > 0) {
            ll factor = (ll)(p - 1) * modpow(p, MOD - 2) % MOD;
            ans = ans * modpow(factor, Cp) % MOD;
        }
        for (size_t z = start; z < pos; z++) {
            int u = order[(int)(occ[z] % baseKey)];
            mark[u] = 0;
        }
    }
    if (parity) ans = (MOD - ans) % MOD;
    printf("%lld\n", ans);
    return 0;
}
