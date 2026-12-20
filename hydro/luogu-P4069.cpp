#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 100005;
static const ll BIG = 4000000000000000000LL; /* 4e18 */
static const ll INIT = 123456789123456789LL;

/* ---------------- fast input ---------------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline char gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}

static inline ll readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == 0) return 0;
        c = gc();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return sgn * x;
}

/* ---------------- graph ---------------- */
int n, m;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
ll ew[2 * MAXN];

static inline void addEdge(int u, int v, ll w) {
    to[++ecnt] = v; ew[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt;
}

/* ---------------- hld ---------------- */
int par_[MAXN], heavy[MAXN], sz[MAXN], dep_[MAXN];
ll dist_[MAXN];
int top_[MAXN], pos_[MAXN], rk_[MAXN];
ll xv[MAXN];

/* ---------------- lichao segment tree ---------------- */
ll lk[MAXN * 4], lb[MAXN * 4], mnv[MAXN * 4];

static inline ll evalLine(ll kk, ll bb, ll x) {
    lll r = (lll)kk * x + bb;
    if (r > (lll)BIG) return BIG;
    if (r < -(lll)BIG) return -BIG;
    return (ll)r;
}

static void build(int p, int l, int r) {
    lk[p] = 0; lb[p] = BIG; mnv[p] = INIT;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
}

static inline void pull(int p, int l, int r) {
    ll best = mnv[p];
    ll a1 = evalLine(lk[p], lb[p], xv[l]);
    ll a2 = evalLine(lk[p], lb[p], xv[r]);
    if (a1 < best) best = a1;
    if (a2 < best) best = a2;
    if (mnv[p << 1] < best) best = mnv[p << 1];
    if (mnv[p << 1 | 1] < best) best = mnv[p << 1 | 1];
    mnv[p] = best;
}

/* insert a line that is valid on the whole interval [l, r] */
static void addLine(int p, int l, int r, ll nk, ll nb) {
    int mid = (l + r) >> 1;
    ll xl = xv[l], xm = xv[mid], xr = xv[r];
    bool lef = ((lll)nk * xl + nb) < ((lll)lk[p] * xl + lb[p]);
    bool mid_ = ((lll)nk * xm + nb) < ((lll)lk[p] * xm + lb[p]);
    if (mid_) {
        ll tk = lk[p], tb = lb[p];
        lk[p] = nk; lb[p] = nb; nk = tk; nb = tb;
    }
    if (l == r) {
        ll v = evalLine(lk[p], lb[p], xl);
        if (v < mnv[p]) mnv[p] = v;
        return;
    }
    if (lef != mid_) addLine(p << 1, l, mid, nk, nb);
    else addLine(p << 1 | 1, mid + 1, r, nk, nb);
    pull(p, l, r);
}

/* insert a line valid on [ql, qr] */
static void segInsert(int p, int l, int r, int ql, int qr, ll nk, ll nb) {
    if (ql <= l && r <= qr) { addLine(p, l, r, nk, nb); return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) segInsert(p << 1, l, mid, ql, qr, nk, nb);
    if (qr > mid) segInsert(p << 1 | 1, mid + 1, r, ql, qr, nk, nb);
    pull(p, l, r);
}

static ll segQuery(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mnv[p];
    int mid = (l + r) >> 1;
    int nl = l > ql ? l : ql;
    int nr = r < qr ? r : qr;
    ll res = evalLine(lk[p], lb[p], xv[nl]);
    ll t = evalLine(lk[p], lb[p], xv[nr]);
    if (t < res) res = t;
    if (ql <= mid) { t = segQuery(p << 1, l, mid, ql, qr); if (t < res) res = t; }
    if (qr > mid) { t = segQuery(p << 1 | 1, mid + 1, r, ql, qr); if (t < res) res = t; }
    return res;
}

/* ---------------- path helpers ---------------- */
static inline int lca(int u, int v) {
    while (top_[u] != top_[v]) {
        if (dep_[top_[u]] < dep_[top_[v]]) swap(u, v);
        u = par_[top_[u]];
    }
    return dep_[u] < dep_[v] ? u : v;
}

static void pathUpdate(int u, int anc, ll nk, ll nb) {
    while (top_[u] != top_[anc]) {
        segInsert(1, 1, n, pos_[top_[u]], pos_[u], nk, nb);
        u = par_[top_[u]];
    }
    segInsert(1, 1, n, pos_[anc], pos_[u], nk, nb);
}

static ll pathQuery(int u, int v) {
    ll res = BIG;
    while (top_[u] != top_[v]) {
        if (dep_[top_[u]] < dep_[top_[v]]) swap(u, v);
        ll t = segQuery(1, 1, n, pos_[top_[u]], pos_[u]);
        if (t < res) res = t;
        u = par_[top_[u]];
    }
    if (dep_[u] > dep_[v]) swap(u, v);
    ll t = segQuery(1, 1, n, pos_[u], pos_[v]);
    if (t < res) res = t;
    return res;
}

static inline ll clamp128(lll v) {
    if (v > (lll)BIG) return BIG;
    if (v < -(lll)BIG) return -BIG;
    return (ll)v;
}

int main() {
    n = (int)readInt();
    m = (int)readInt();
    for (int i = 1; i < n; i++) {
        int u = (int)readInt(), v = (int)readInt();
        ll w = readInt();
        addEdge(u, v, w);
        addEdge(v, u, w);
    }

    /* iterative dfs order */
    static int stk[MAXN], order[MAXN];
    int sp = 0, ocnt = 0;
    par_[1] = 0; dep_[1] = 0; dist_[1] = 0;
    stk[sp++] = 1;
    while (sp > 0) {
        int u = stk[--sp];
        order[ocnt++] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par_[u]) continue;
            par_[v] = u;
            dep_[v] = dep_[u] + 1;
            dist_[v] = dist_[u] + ew[e];
            stk[sp++] = v;
        }
    }

    /* subtree sizes and heavy child */
    for (int i = ocnt - 1; i >= 0; i--) {
        int u = order[i];
        sz[u] = 1; heavy[u] = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par_[u]) continue;
            sz[u] += sz[v];
            if (heavy[u] == 0 || sz[v] > sz[heavy[u]]) heavy[u] = v;
        }
    }

    /* heavy chains */
    int timer = 0;
    for (int i = 0; i < ocnt; i++) {
        int u = order[i];
        if (u == 1 || heavy[par_[u]] != u) {
            for (int v = u; v; v = heavy[v]) {
                top_[v] = u;
                pos_[v] = ++timer;
                rk_[timer] = v;
            }
        }
    }
    for (int i = 1; i <= n; i++) xv[i] = dist_[rk_[i]];

    build(1, 1, n);

    for (int qi = 0; qi < m; qi++) {
        int op = (int)readInt();
        if (op == 1) {
            int s = (int)readInt(), t = (int)readInt();
            ll a = readInt(), b = readInt();
            int l = lca(s, t);
            /* part s -> l : value = -a*dist[r] + a*dist[s] + b */
            lll k1 = -(lll)a;
            lll b1 = (lll)a * dist_[s] + b;
            pathUpdate(s, l, clamp128(k1), clamp128(b1));
            /* part t -> l : value = a*dist[r] + a*(dist[s]-2*dist[l]) + b */
            lll k2 = (lll)a;
            lll b2 = (lll)a * ((lll)dist_[s] - 2 * (lll)dist_[l]) + b;
            pathUpdate(t, l, clamp128(k2), clamp128(b2));
        } else {
            int s = (int)readInt(), t = (int)readInt();
            printf("%lld\n", pathQuery(s, t));
        }
    }
    return 0;
}
