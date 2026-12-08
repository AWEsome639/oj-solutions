// UOJ #776 【CSP-S 2022】数据传输
// Model: tree T (n<=2e5), vertex weights v. Allowed jump: tree-distance <= k (k<=3).
// Need min vertex-weight path s->t in the k-th power graph T^k, Q<=2e5 queries.
// k=1: path sum. k=2: DP on s-t path (off-path never helps for k<=2).
// k=3: DP on s-t path with states P_i / N_i (N_i = cheapest neighbour of p_i),
//      transitions  P_i->P_{i+1..i+3}, P_i->N_{i+1..i+2}, N_i->P_{i+1..i+2}, N_i->N_{i+1}.
//      State vector (P_i, P_{i-1}, N_i, M_i=min(P_{i-2},N_{i-1})) => 4x4 min-plus matrix per vertex;
//      binary lifting of matrix blocks; query splits at LCA into two upward DP halves.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MAXN = 200005;
static const int MAXL = 19;
static const ll INF = (ll)4e18;

static int n, Q, K;
static int val[MAXN];
static ll nminv[MAXN];
static int head[MAXN], tote, TO[MAXN * 2], NXT[MAXN * 2];
static inline void addEdge(int u, int v) { TO[++tote] = v; NXT[tote] = head[u]; head[u] = tote; }
static int par[MAXN], dep[MAXN];
static int anc[MAXL][MAXN];
static int LOGN;
static ll *blk = NULL;
static int MS, MS2;

static inline void mulMat(const ll *A, const ll *B, ll *C) {
    for (int i = 0; i < MS; i++)
        for (int j = 0; j < MS; j++) {
            ll best = INF;
            for (int t = 0; t < MS; t++) {
                ll x = A[i * MS + t], y = B[t * MS + j];
                if (x < INF && y < INF) {
                    ll z = x + y;
                    if (z < best) best = z;
                }
            }
            C[i * MS + j] = best;
        }
}
static inline void applyMat(const ll *A, ll *st) {
    ll r[4];
    for (int i = 0; i < MS; i++) {
        ll best = INF;
        for (int t = 0; t < MS; t++) {
            ll x = A[i * MS + t], y = st[t];
            if (x < INF && y < INF) {
                ll z = x + y;
                if (z < best) best = z;
            }
        }
        r[i] = best;
    }
    for (int i = 0; i < MS; i++) st[i] = r[i];
}
static inline void step(ll *st, int x) {
    if (K == 3) {
        ll a = st[0], b = st[1], c = st[2], d = st[3];
        ll m1 = min(min(a, b), min(c, d));
        ll m2 = min(min(a, b), c);
        st[0] = (ll)val[x] + m1;
        st[1] = a;
        st[2] = nminv[x] + m2;
        st[3] = min(b, c);
    } else {
        ll a = st[0], b = st[1];
        st[0] = (ll)val[x] + min(a, b);
        st[1] = a;
    }
}
static inline void applyProd(int s, int D, ll *st) {
    int x = s;
    for (int j = 0; j < LOGN; j++)
        if ((D >> j) & 1) {
            applyMat(blk + ((size_t)j * (n + 1) + x) * MS2, st);
            x = anc[j][x];
        }
}
static int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int j = 0; j < LOGN; j++)
        if ((d >> j) & 1) u = anc[j][u];
    if (u == v) return u;
    for (int j = LOGN - 1; j >= 0; j--)
        if (anc[j][u] != anc[j][v]) { u = anc[j][u]; v = anc[j][v]; }
    return par[u];
}
static ll suma[MAXN];

// ---------- fast IO ----------
static char ibuf[1 << 24], *ip = ibuf, *iend = ibuf;
static inline int readInt() {
    while (ip < iend && (*ip < '0' || *ip > '9')) ++ip;
    int x = 0;
    while (ip < iend && *ip >= '0' && *ip <= '9') { x = x * 10 + (*ip - '0'); ++ip; }
    return x;
}
static char obuf[1 << 24];
static int olen = 0;
static inline void writeLL(ll x) {
    if (x == 0) { obuf[olen++] = '0'; obuf[olen++] = '\n'; return; }
    char tmp[24]; int t = 0;
    while (x) { tmp[t++] = char('0' + x % 10); x /= 10; }
    while (t) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}

int main() {
    size_t got = fread(ibuf, 1, sizeof(ibuf), stdin);
    iend = ibuf + got;
    n = readInt(); Q = readInt(); K = readInt();
    for (int i = 1; i <= n; i++) { val[i] = readInt(); nminv[i] = INF; }
    tote = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;
    for (int i = 1; i < n; i++) {
        int a = readInt(), b = readInt();
        addEdge(a, b); addEdge(b, a);
    }
    for (int u = 1; u <= n; u++)
        for (int e = head[u]; e; e = NXT[e]) {
            int w = TO[e];
            if ((ll)val[w] < nminv[u]) nminv[u] = val[w];
        }
    // BFS order for parent/depth
    static int que[MAXN];
    int qh = 0, qt = 0;
    static char vis[MAXN];
    que[qt++] = 1; vis[1] = 1; par[1] = 0; dep[1] = 0;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e; e = NXT[e]) {
            int w = TO[e];
            if (!vis[w]) { vis[w] = 1; par[w] = u; dep[w] = dep[u] + 1; que[qt++] = w; }
        }
    }
    int maxd = 0;
    for (int v = 1; v <= n; v++) if (dep[v] > maxd) maxd = dep[v];
    LOGN = 1;
    while ((1 << LOGN) <= maxd) LOGN++;
    for (int v = 1; v <= n; v++) anc[0][v] = par[v];
    anc[0][0] = 0;
    for (int j = 1; j < LOGN; j++)
        for (int v = 0; v <= n; v++) anc[j][v] = anc[j - 1][anc[j - 1][v]];

    if (K == 1) {
        // prefix sums along root paths (iterative BFS order already parent-first)
        suma[1] = val[1];
        for (int i = 1; i < qt; i++) { int u = que[i]; suma[u] = suma[par[u]] + val[u]; }
        for (int qi = 0; qi < Q; qi++) {
            int s = readInt(), t = readInt();
            int h = lca(s, t);
            writeLL(suma[s] + suma[t] - 2 * suma[h] + val[h]);
        }
        fwrite(obuf, 1, olen, stdout);
        return 0;
    }

    MS = (K == 3) ? 4 : 2;
    MS2 = MS * MS;
    blk = (ll *)malloc((size_t)LOGN * (n + 1) * MS2 * sizeof(ll));
    if (!blk) return 1;
    // vertex 0 = identity at all levels
    for (int j = 0; j < LOGN; j++) {
        ll *M = blk + ((size_t)j * (n + 1) + 0) * MS2;
        for (int i = 0; i < MS; i++)
            for (int t = 0; t < MS; t++) M[i * MS + t] = (i == t) ? 0 : INF;
    }
    for (int v = 1; v <= n; v++) {
        ll *M = blk + ((size_t)0 * (n + 1) + v) * MS2;
        int x = par[v];
        if (K == 3) {
            if (x == 0) {
                for (int i = 0; i < MS; i++)
                    for (int t = 0; t < MS; t++) M[i * MS + t] = (i == t) ? 0 : INF;
            } else {
                ll vv = val[x], nn = nminv[x];
                M[0] = vv; M[1] = vv; M[2] = vv; M[3] = vv;
                M[4] = 0;  M[5] = INF; M[6] = INF; M[7] = INF;
                M[8] = nn; M[9] = nn; M[10] = nn; M[11] = INF;
                M[12] = INF; M[13] = 0; M[14] = 0; M[15] = INF;
            }
        } else {
            if (x == 0) {
                for (int i = 0; i < MS; i++)
                    for (int t = 0; t < MS; t++) M[i * MS + t] = (i == t) ? 0 : INF;
            } else {
                ll vv = val[x];
                M[0] = vv; M[1] = vv;
                M[2] = 0;  M[3] = INF;
            }
        }
    }
    for (int j = 1; j < LOGN; j++) {
        const ll *prev = blk + ((size_t)(j - 1) * (n + 1)) * MS2;
        ll *cur = blk + ((size_t)j * (n + 1)) * MS2;
        for (int v = 0; v <= n; v++) {
            const ll *A = prev + (size_t)anc[j - 1][v] * MS2;
            const ll *B = prev + (size_t)v * MS2;
            mulMat(A, B, cur + (size_t)v * MS2);
        }
    }

    for (int qi = 0; qi < Q; qi++) {
        int s = readInt(), t = readInt();
        int h = lca(s, t);
        int Ds = dep[s] - dep[h], Dt = dep[t] - dep[h];
        ll ans = INF;
        if (K == 2 || K == 3) {
            int lim = (K == 2) ? 2 : 3;
            int na = min(lim, Ds), nb = min(lim, Dt);
            ll fP[4], fN[4], gP[4], gN[4];
            for (int i = 0; i < 4; i++) { fP[i] = fN[i] = gP[i] = gN[i] = INF; }
            // s side
            {
                int base = (Ds > lim) ? Ds - lim : 0;
                ll st[4] = { (ll)val[s], INF, INF, INF };
                applyProd(s, base, st);
                int x = s;
                if (base) {
                    // climb base times to vertex at layer base
                    for (int j = 0; j < LOGN; j++)
                        if ((base >> j) & 1) x = anc[j][x];
                }
                for (int d = base; d <= Ds; d++) {
                    int a = Ds - d;
                    if (a <= lim) { fP[a] = st[0]; fN[a] = st[2]; }
                    if (d < Ds) { x = par[x]; step(st, x); }
                }
            }
            // t side
            {
                int base = (Dt > lim) ? Dt - lim : 0;
                ll st[4] = { (ll)val[t], INF, INF, INF };
                applyProd(t, base, st);
                int x = t;
                if (base) {
                    for (int j = 0; j < LOGN; j++)
                        if ((base >> j) & 1) x = anc[j][x];
                }
                for (int d = base; d <= Dt; d++) {
                    int b = Dt - d;
                    if (b <= lim) { gP[b] = st[0]; gN[b] = st[2]; }
                    if (d < Dt) { x = par[x]; step(st, x); }
                }
            }
            if (K == 2) {
                for (int a = 0; a <= na; a++)
                    for (int b = 0; b <= nb; b++) {
                        if (a + b > 2) continue;
                        if (a == 0 && b == 0) {
                            if (fP[0] < INF && gP[0] < INF) ans = min(ans, fP[0] + gP[0] - val[h]);
                        } else if (fP[a] < INF && gP[b] < INF) {
                            ans = min(ans, fP[a] + gP[b]);
                        }
                    }
            } else {
                for (int a = 0; a <= na; a++)
                    for (int b = 0; b <= nb; b++) {
                        if (a + b <= 3) {
                            if (a == 0 && b == 0) {
                                if (fP[0] < INF && gP[0] < INF) ans = min(ans, fP[0] + gP[0] - val[h]);
                            } else if (fP[a] < INF && gP[b] < INF) ans = min(ans, fP[a] + gP[b]);
                        }
                        if (a + b <= 2) {
                            if (fN[a] < INF && gP[b] < INF) ans = min(ans, fN[a] + gP[b]);
                            if (fP[a] < INF && gN[b] < INF) ans = min(ans, fP[a] + gN[b]);
                        }
                        if (a + b <= 1) {
                            if (fN[a] < INF && gN[b] < INF) ans = min(ans, fN[a] + gN[b]);
                        }
                    }
            }
        }
        writeLL(ans);
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
