#include <bits/stdc++.h>
using namespace std;

// ---------- fast input ----------
static const int IBUFSZ = 1 << 16;
static char ibuf[IBUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = (int)(x * sgn);
    return true;
}

// ---------- iterative DSU with path halving + union by size ----------
struct DSU {
    vector<int> par, sz;
    explicit DSU(int n) : par(n), sz(n, 1) {
        for (int i = 0; i < n; ++i) par[i] = i;
    }
    int find(int x) {
        int r = x;
        while (par[r] != r) r = par[r];
        while (par[x] != r) {
            int nx = par[x];
            par[x] = r;
            x = nx;
        }
        return r;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) { int t = a; a = b; b = t; }
        par[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    int n = 0, m = 0;
    if (!readInt(n)) return 0;
    if (!readInt(m)) m = 0;
    if (n < 0) n = 0;
    if (m < 0) m = 0;

    vector<int> ex(m), ey(m);
    vector< vector<int> > adj(n > 0 ? n : 1);

    for (int i = 0; i < m; ++i) {
        int x = 0, y = 0;
        if (!readInt(x)) x = 0;
        if (!readInt(y)) y = 0;
        ex[i] = x;
        ey[i] = y;
        if (x >= 0 && x < n && y >= 0 && y < n) {
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
    }

    int k = 0;
    if (!readInt(k)) k = 0;
    if (k < 0) k = 0;

    vector<int> del(k, -1);
    vector<char> destroyed(n > 0 ? n : 1, 0);

    for (int i = 0; i < k; ++i) {
        int v = -1;
        if (!readInt(v)) v = -1;
        del[i] = v;
        if (v >= 0 && v < n) destroyed[v] = 1;
    }

    // Build the state after all k destructions:
    // only vertices not in the destroyed list are active.
    DSU dsu(n > 0 ? n : 1);
    long long comp = 0;
    for (int v = 0; v < n; ++v) {
        if (!destroyed[v]) ++comp;
    }
    for (int i = 0; i < m; ++i) {
        int x = ex[i], y = ey[i];
        if (x < 0 || x >= n || y < 0 || y >= n) continue;
        if (destroyed[x] || destroyed[y]) continue;
        if (dsu.unite(x, y)) --comp;
    }

    vector<long long> ans(k + 1, 0);
    ans[k] = comp;

    // Add the destroyed vertices back one by one, in reverse order.
    for (int i = k - 1; i >= 0; --i) {
        int v = del[i];
        if (v < 0 || v >= n) {
            // Should not happen with valid input; keep answer as is.
            ans[i] = comp;
            continue;
        }
        destroyed[v] = 0;   // reactivate v
        ++comp;
        const vector<int> &nb = adj[v];
        for (size_t j = 0; j < nb.size(); ++j) {
            int u = nb[j];
            if (u < 0 || u >= n) continue;
            if (destroyed[u]) continue;
            if (dsu.unite(v, u)) --comp;
        }
        ans[i] = comp;
    }

    // Output ans[0] (initial) ... ans[k] (after all destructions)
    string out;
    out.reserve((size_t)(k + 1) * 8 + 16);
    char tmp[24];
    for (int i = 0; i <= k; ++i) {
        long long val = ans[i];
        int len = 0;
        if (val == 0) {
            tmp[len++] = '0';
        } else {
            bool neg = (val < 0);
            unsigned long long uv = neg ? (unsigned long long)(-(val + 1)) + 1ULL
                                        : (unsigned long long)val;
            if (neg) tmp[len++] = '-';
            char rev[24];
            int rl = 0;
            while (uv > 0) { rev[rl++] = char('0' + (uv % 10)); uv /= 10; }
            while (rl > 0) tmp[len++] = rev[--rl];
        }
        out.append(tmp, len);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
