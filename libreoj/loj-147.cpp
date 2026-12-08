#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MAXN = 1000005, MAXE = 2000005, LOG = 20;
static int head[MAXN], nxt[MAXE], to[MAXE], ecnt = 0;
static int par_[MAXN], tin[MAXN], ord_[MAXN], sz[MAXN], dep[MAXN], stk[MAXN];
static ll v0[MAXN], base_[MAXN], pv[MAXN];
static ll C1[MAXN], C2[MAXN], TB[MAXN];
static int up[LOG][MAXN];
static int n, m, R;
static char ibuf[1 << 24];
static int ilen = 0, ipos = 0;
static inline int rdChar() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline ll readLL() {
    int c = rdChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = rdChar();
    if (c == -1) return 0;
    int sign = 1;
    if (c == '-') { sign = -1; c = rdChar(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = rdChar(); }
    return x * sign;
}
static char obuf[1 << 22];
static int olen = 0;
static inline void flushOut() { if (olen > 0) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
static inline void writeLL(ll x) {
    char tmp[24]; int t = 0;
    if (x == 0) tmp[t++] = '0';
    if (x < 0) { if (olen >= (int)sizeof(obuf) - 32) flushOut(); obuf[olen++] = '-'; x = -x; }
    while (x > 0) { tmp[t++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (t > 0) { if (olen >= (int)sizeof(obuf) - 32) flushOut(); obuf[olen++] = tmp[--t]; }
}
static inline void addEdge(int u, int w) { to[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++; }
static inline void upd(ll* B, int i, ll x) { for (; i <= n; i += i & -i) B[i] += x; }
static inline ll qry(ll* B, int i) { ll r = 0; for (; i > 0; i -= i & -i) r += B[i]; return r; }
static inline void rAdd(ll* B, int l, int r, ll x) { upd(B, l, x); if (r + 1 <= n) upd(B, r + 1, -x); }
static int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int k = LOG - 1; k >= 0; --k) if ((d >> k) & 1) a = up[k][a];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; --k) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    return up[0][a];
}
static inline ll pathFromRoot(int z) {
    return base_[z] + qry(C1, tin[z]) * (ll)dep[z] + qry(C2, tin[z]);
}
int main() {
    n = (int)readLL(); m = (int)readLL(); R = (int)readLL();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) v0[i] = readLL();
    for (int i = 0; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < n - 1; ++i) { int a = (int)readLL(), b = (int)readLL(); addEdge(a, b); addEdge(b, a); }
    int top = 0, cnt = 0;
    stk[top++] = R; par_[R] = 0; dep[R] = 1;
    while (top > 0) {
        int u = stk[--top];
        ord_[++cnt] = u; tin[u] = cnt;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int w = to[e];
            if (w != par_[u]) { par_[w] = u; dep[w] = dep[u] + 1; stk[top++] = w; }
        }
    }
    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = n; i >= 1; --i) { int u = ord_[i]; if (par_[u]) sz[par_[u]] += sz[u]; }
    for (int i = 1; i <= n; ++i) up[0][i] = par_[i] ? par_[i] : i;
    for (int k = 1; k < LOG; ++k) for (int i = 1; i <= n; ++i) up[k][i] = up[k-1][up[k-1][i]];
    base_[R] = v0[R];
    for (int i = 2; i <= n; ++i) { int u = ord_[i]; base_[u] = base_[par_[u]] + v0[u]; }
    for (int q = 0; q < m; ++q) {
        int op = (int)readLL();
        if (op == 1) {
            int a = (int)readLL(); ll x = readLL();
            pv[a] += x;
            rAdd(C2, tin[a], tin[a] + sz[a] - 1, x);
        } else if (op == 2) {
            int a = (int)readLL(); ll x = readLL();
            int L = tin[a], Rr = tin[a] + sz[a] - 1;
            rAdd(C1, L, Rr, x);
            rAdd(C2, L, Rr, x * (ll)(1 - dep[a]));
            rAdd(TB, L, Rr, x);
        } else {
            int a = (int)readLL(), b = (int)readLL();
            int l = lca(a, b);
            ll sa = pathFromRoot(a), sb = pathFromRoot(b), sl = pathFromRoot(l);
            ll vl = v0[l] + pv[l] + qry(TB, tin[l]);
            writeLL(sa + sb - 2 * sl + vl);
            if (olen >= (int)sizeof(obuf) - 32) flushOut();
            obuf[olen++] = '\n';
        }
    }
    flushOut();
    return 0;
}
