#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static int readInt() {
    char c;
    do { if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return 0; } c = ibuf[ipos++]; } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return x; }
        c = ibuf[ipos++];
    }
    return x;
}

int main() {
    freopen("barrack.in", "r", stdin);
    freopen("barrack.out", "w", stdout);
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    vector<int> head(n + 1, -1), to(2 * m), nxt(2 * m), eid(2 * m);
    vector<int> U(m), V(m);
    int ec = 0;
    for (int i = 0; i < m; ++i) {
        int u = readInt(), v = readInt();
        U[i] = u; V[i] = v;
        to[ec] = v; eid[ec] = i; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; eid[ec] = i; nxt[ec] = head[v]; head[v] = ec++;
    }

    // Iterative Tarjan bridge finding (recursion depth could be 5e5).
    vector<int> dfn(n + 1, 0), low(n + 1, 0), pe(n + 1, -1), pv(n + 1, 0), cur(n + 1, -1);
    vector<char> isBridge(m, 0);
    vector<int> st;
    st.reserve(n);
    int timer = 0;
    // graph is guaranteed connected
    dfn[1] = low[1] = ++timer;
    cur[1] = head[1];
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        bool pushed = false;
        while (cur[u] != -1) {
            int e = cur[u];
            cur[u] = nxt[e];
            int v = to[e], id = eid[e];
            if (id == pe[u]) continue;
            if (!dfn[v]) {
                pe[v] = id; pv[v] = u;
                dfn[v] = low[v] = ++timer;
                cur[v] = head[v];
                st.push_back(v);
                pushed = true;
                break;
            } else if (dfn[v] < low[u]) {
                low[u] = dfn[v];
            }
        }
        if (pushed) continue;
        st.pop_back();
        if (pv[u]) {
            int p = pv[u];
            if (low[u] < low[p]) low[p] = low[u];
            if (low[u] > dfn[p]) isBridge[pe[u]] = 1;
        }
    }

    // 2-edge-connected components, iterative.
    vector<int> comp(n + 1, 0), sz(n + 1, 0);
    int C = 0;
    vector<int> stk;
    stk.reserve(n);
    for (int i = 1; i <= n; ++i) {
        if (comp[i]) continue;
        ++C;
        sz[C] = 0;
        comp[i] = C;
        stk.clear();
        stk.push_back(i);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            ++sz[C];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (isBridge[eid[e]]) continue;
                int v = to[e];
                if (!comp[v]) { comp[v] = C; stk.push_back(v); }
            }
        }
    }

    vector<vector<int> > tree(C + 1);
    int bridgeCnt = 0;
    for (int i = 0; i < m; ++i) {
        if (isBridge[i]) {
            int cu = comp[U[i]], cv = comp[V[i]];
            tree[cu].push_back(cv);
            tree[cv].push_back(cu);
            ++bridgeCnt;
        }
    }

    int mx = max(n, m) + 2;
    vector<long long> pw2(mx, 1);
    for (int i = 1; i < mx; ++i) pw2[i] = pw2[i - 1] * 2 % MOD;

    // root the bridge tree, iterative order.
    vector<int> par(C + 1, 0), order;
    order.reserve(C);
    par[1] = -1;
    stk.clear();
    stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (size_t j = 0; j < tree[u].size(); ++j) {
            int v = tree[u][j];
            if (v == par[u]) continue;
            par[v] = u;
            stk.push_back(v);
        }
    }

    // DP on bridge tree.
    // E[u]: weight of empty selection in subtree u (all bridges inside free).
    // W[u]: sum over selections in subtree u (empty allowed), assuming there
    //       is at least one chosen vertex OUTSIDE subtree u; then every bridge
    //       u-v with v nonempty is separating (forced guarded, factor 1).
    // H[u]: sum over NONEMPTY selections in subtree u, assuming outside u is
    //       empty; bridge u-v is separating iff BOTH sides inside T_u nonempty.
    // A bridge separating chosen vertices has 1 choice (must be guarded),
    // otherwise it has 2 choices (guarded or not).
    vector<long long> E(C + 1, 1), W(C + 1, 1), H(C + 1, 0);
    vector<int> kids;
    vector<long long> pref, suff, qv, dv;
    for (int idx = C - 1; idx >= 0; --idx) {
        int u = order[idx];
        kids.clear();
        for (size_t j = 0; j < tree[u].size(); ++j) {
            int v = tree[u][j];
            if (par[v] == u) kids.push_back(v);
        }
        int d = (int)kids.size();
        pref.assign(d + 1, 1);
        suff.assign(d + 1, 1);
        qv.resize(d); dv.resize(d);
        long long P = 1, prodFree = 1;
        for (int i = 0; i < d; ++i) {
            int v = kids[i];
            long long freev = 2 * E[v] % MOD;
            long long sumv = (W[v] + E[v]) % MOD;
            pref[i] = 0; // placeholder overwritten below
            qv[i] = freev;
            long long del = (2 * H[v] % MOD - ((W[v] - E[v] + MOD) % MOD) + MOD) % MOD;
            dv[i] = del;
            P = P * sumv % MOD;
            prodFree = prodFree * freev % MOD;
        }
        pref[0] = 1;
        for (int i = 0; i < d; ++i) pref[i + 1] = pref[i] * qv[i] % MOD;
        suff[d] = 1;
        for (int i = d - 1; i >= 0; --i) suff[i] = suff[i + 1] * qv[i] % MOD;
        long long sumDelta = 0;
        for (int i = 0; i < d; ++i) {
            long long except = pref[i] * suff[i + 1] % MOD;
            sumDelta = (sumDelta + dv[i] * except) % MOD;
        }
        long long K = (pw2[sz[u]] - 1 + MOD) % MOD;
        E[u] = prodFree;
        W[u] = pw2[sz[u]] * P % MOD;
        long long h = (K * P + (P - E[u] + MOD) + sumDelta) % MOD;
        H[u] = h;
    }

    long long ans = H[1] * pw2[m - bridgeCnt] % MOD;
    printf("%lld\n", ans);
    return 0;
}
