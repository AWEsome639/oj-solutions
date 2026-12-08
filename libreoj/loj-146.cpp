#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MAXN = 1000005, MAXE = 2000005, LOG = 20;
static int head[MAXN], nxt[MAXE], to[MAXE], ecnt = 0;
static int par_[MAXN], tin[MAXN], ord_[MAXN], sz[MAXN], dep[MAXN], stk[MAXN];
static ll v_[MAXN];
static int up[LOG][MAXN];
static ll B1[MAXN], B2[MAXN], preV[MAXN];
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
static inline void bitAdd(ll* B, int i, ll x) { for (; i <= n; i += i & -i) B[i] += x; }
static inline ll bitSum(ll* B, int i) { ll r = 0; for (; i > 0; i -= i & -i) r += B[i]; return r; }
static inline ll rangeSum(ll* B, int l, int r) { return bitSum(B, r) - bitSum(B, l - 1); }
static inline void dAdd(int u, ll x) {
    int p = tin[u];
    bitAdd(B1, p, x);
    bitAdd(B2, p, x * (ll)dep[u]);
}
static int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int k = LOG - 1; k >= 0; --k) if ((d >> k) & 1) a = up[k][a];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; --k) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    return up[0][a];
}
int main() {
    n = (int)readLL(); m = (int)readLL(); R = (int)readLL();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) v_[i] = readLL();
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
    for (int i = 1; i <= n; ++i) preV[i] = preV[i-1] + v_[ord_[i]];
    for (int q = 0; q < m; ++q) {
        int op = (int)readLL();
        if (op == 1) {
            int a = (int)readLL(), b = (int)readLL(); ll x = readLL();
            int l = lca(a, b);
            dAdd(a, x); dAdd(b, x); dAdd(l, -x);
            if (par_[l]) dAdd(par_[l], -x);
        } else if (op == 2) {
            int a = (int)readLL();
            int L = tin[a], Rr = tin[a] + sz[a] - 1;
            writeLL(v_[a] + rangeSum(B1, L, Rr));
            if (olen >= (int)sizeof(obuf) - 32) flushOut();
            obuf[olen++] = '\n';
        } else {
            int a = (int)readLL();
            int L = tin[a], Rr = tin[a] + sz[a] - 1;
            ll base = preV[Rr] - preV[L - 1];
            ll s1 = rangeSum(B1, L, Rr), s2 = rangeSum(B2, L, Rr);
            writeLL(base + s2 - (ll)(dep[a] - 1) * s1);
            if (olen >= (int)sizeof(obuf) - 32) flushOut();
            obuf[olen++] = '\n';
        }
    }
    flushOut();
    return 0;
}
