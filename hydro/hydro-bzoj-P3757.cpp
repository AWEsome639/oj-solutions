#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int LOGN = 17;

int n, m;
int colr[MAXN];
vector<int> g[MAXN];

int tour_[2 * MAXN + 5];
int firstp[MAXN], lastp[MAXN], tmr;
int dep[MAXN], par_[LOGN][MAXN];

unsigned char inSet[MAXN];
int cntc[MAXN];
int distinct_;

int res[2 * MAXN];

struct Query {
    int l, r, ex, a, b, id;
    unsigned long long ord;
};
Query qs[2 * MAXN];
int qcnt;

static inline void toggle(int x) {
    if (inSet[x]) {
        inSet[x] = 0;
        if (--cntc[colr[x]] == 0) --distinct_;
    } else {
        inSet[x] = 1;
        if (++cntc[colr[x]] == 1) ++distinct_;
    }
}

static int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int k = 0; k < LOGN; k++)
        if ((d >> k) & 1) u = par_[k][u];
    if (u == v) return u;
    for (int k = LOGN - 1; k >= 0; k--)
        if (par_[k][u] != par_[k][v]) { u = par_[k][u]; v = par_[k][v]; }
    return par_[0][u];
}

// Hilbert order over (l, r); only affects the visiting order, never the answers.
static unsigned long long hilbertOrder(int x, int y, int pw, int rot) {
    if (pw == 0) return 0;
    int h = 1 << (pw - 1);
    int seg = (x < h) ? ((y < h) ? 0 : 3) : ((y < h) ? 1 : 2);
    seg = (seg + rot) & 3;
    const int rotDelta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ h), ny = y & (y ^ h);
    int nrot = (rot + rotDelta[seg]) & 3;
    unsigned long long sub = 1ull << (2 * pw - 2);
    unsigned long long ans = (unsigned long long)seg * sub;
    unsigned long long add = hilbertOrder(nx, ny, pw - 1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (sub - add - 1);
    return ans;
}

static char ibuf[1 << 23];
static int ipos = 0, ilen = 0;
static inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') x = x * 10 + (ibuf[ipos++] - '0');
    return x;
}

int main() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; i++) colr[i] = readInt();

    int root = -1;
    for (int i = 0; i < n; i++) {
        int x = readInt(), y = readInt();
        if (x == 0) { root = y; continue; }
        if (y == 0) { root = x; continue; }
        g[x].push_back(y);
        g[y].push_back(x);
    }
    if (root < 1 || root > n) root = 1;

    // iterative DFS: entry/exit Euler tour (length 2n), depth, binary-lifting table
    static int stk[MAXN], itp[MAXN];
    int top = 0;
    dep[root] = 0;
    par_[0][root] = root;
    for (int k = 1; k < LOGN; k++) par_[k][root] = root;
    stk[top++] = root;
    firstp[root] = ++tmr;
    tour_[tmr] = root;
    while (top > 0) {
        int u = stk[top - 1];
        if (itp[u] < (int)g[u].size()) {
            int v = g[u][itp[u]++];
            if (v == par_[0][u]) continue;
            par_[0][v] = u;
            dep[v] = dep[u] + 1;
            for (int k = 1; k < LOGN; k++) par_[k][v] = par_[k - 1][par_[k - 1][v]];
            firstp[v] = ++tmr;
            tour_[tmr] = v;
            stk[top++] = v;
        } else {
            lastp[u] = ++tmr;
            tour_[tmr] = u;
            --top;
        }
    }

    qcnt = (m > 0 ? m : 0);
    for (int i = 0; i < qcnt; i++) {
        int u = readInt(), v = readInt(), a = readInt(), b = readInt();
        if (firstp[u] > firstp[v]) swap(u, v);
        int w = lca(u, v);
        Query &q = qs[i];
        q.id = i;
        q.a = a;
        q.b = b;
        if (w == u) {
            q.l = firstp[u];
            q.r = firstp[v];
            q.ex = 0;
        } else {
            q.l = lastp[u];
            q.r = firstp[v];
            q.ex = w;
        }
    }

    for (int i = 0; i < qcnt; i++) qs[i].ord = hilbertOrder(qs[i].l, qs[i].r, 17, 0);
    sort(qs, qs + qcnt, [](const Query &A, const Query &B) { return A.ord < B.ord; });

    int cl = 1, cr = 0;
    distinct_ = 0;
    for (int i = 0; i < qcnt; i++) {
        const Query &q = qs[i];
        while (cr < q.r) toggle(tour_[++cr]);
        while (cl > q.l) toggle(tour_[--cl]);
        while (cr > q.r) toggle(tour_[cr--]);
        while (cl < q.l) toggle(tour_[cl++]);
        int exOn = 0;
        if (q.ex != 0 && !inSet[q.ex]) { toggle(q.ex); exOn = 1; }
        int ans = distinct_;
        if (q.a > 0 && q.b > 0 && q.a != q.b && cntc[q.a] > 0 && cntc[q.b] > 0) --ans;
        res[q.id] = ans;
        if (exOn) toggle(q.ex);
    }

    for (int i = 0; i < qcnt; i++) printf("%d\n", res[i]);
    return 0;
}
