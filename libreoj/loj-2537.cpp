#include <bits/stdc++.h>
using namespace std;

/* PKUWC2018 Minimax (LOJ #2537)

   Rank-compress the TRUE leaf weights w_i (w_i <= 1e9 may exceed MOD, so the
   compression must be done on the real values; only V_i is taken mod MOD).

   For every node keep the distribution of its value over the compressed domain;
   a dynamic segment tree (lazy multiplier) stores it.  For an internal node u
   with children L,R and p = p_u:
       P_u(v) = P_L(v) * [ p*F_R(v) + (1-p)*(1-F_R(v)) ]        (v in supp L)
   (the children's supports are disjoint because all leaf weights differ, so
   P_R(v)=0 there and F_R(v)=P(R<v)=P(R<=v)).  Expanding,
       multiplier = (1-p) + (2p-1)*F_R(v),
   and F_R(v) is constant on any segment-tree range where L is empty, so the
   merge is a segment-tree merge carrying the running prefix mass of the other
   tree: O(total nodes) = O(L log L).
   Answer: sum_i i * V_i * D_i^2  mod 998244353. */

static const int MOD = 998244353;
static const int MAXN = 300005;
static const int MAXND = 4200000;   /* leaves <= (n+1)/2 <= 150000, depth <= 19 */
static const int CHUNK = 1 << 16;

static int lc[MAXND], rc[MAXND], sumv[MAXND], tag[MAXND];
static int nodeCnt;

static int c1[MAXN], c2[MAXN], root_[MAXN], order_[MAXN];
static int pval[MAXN];
static long long wval[MAXN];
static int massAt[MAXN];

static inline int newNode() {
    int u = ++nodeCnt;
    lc[u] = rc[u] = 0;
    sumv[u] = 0;
    tag[u] = 1;
    return u;
}

static inline void apply(int u, long long k) {
    sumv[u] = (int)((long long)sumv[u] * k % MOD);
    tag[u] = (int)((long long)tag[u] * k % MOD);
}

static inline void pushdown(int u) {
    if (tag[u] != 1) {
        if (lc[u]) apply(lc[u], tag[u]);
        if (rc[u]) apply(rc[u], tag[u]);
        tag[u] = 1;
    }
}

static int insertPath(int l, int r, int pos) {
    int u = newNode();
    if (l == r) { sumv[u] = 1; return u; }
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[u] = insertPath(l, mid, pos);
    else rc[u] = insertPath(mid + 1, r, pos);
    int s = sumv[lc[u]] + sumv[rc[u]];
    sumv[u] = (s >= MOD ? s - MOD : s);
    return u;
}

/* prefix mass of the other tree below [l,r] is pa / pb */
static int mergeTrees(int a, int b, int l, int r, long long pa, long long pb, long long p) {
    long long coef1 = (1 - p + MOD) % MOD;          /* (1-p)  */
    long long coef2 = ((2 * p - 1) % MOD + MOD) % MOD; /* (2p-1) */
    if (!a) { apply(b, (coef1 + coef2 * pa) % MOD); return b; }
    if (!b) { apply(a, (coef1 + coef2 * pb) % MOD); return a; }
    if (l == r) {
        int s = sumv[a] + sumv[b];
        sumv[a] = (s >= MOD ? s - MOD : s);
        return a;
    }
    pushdown(a); pushdown(b);
    int mid = (l + r) >> 1;
    int massAl = sumv[lc[a]], massBl = sumv[lc[b]];
    int L = mergeTrees(lc[a], lc[b], l, mid, pa, pb, p);
    int R = mergeTrees(rc[a], rc[b], mid + 1, r, (pa + massAl) % MOD, (pb + massBl) % MOD, p);
    lc[a] = L; rc[a] = R;
    int s = sumv[L] + sumv[R];
    sumv[a] = (s >= MOD ? s - MOD : s);
    return a;
}

static void collect(int u, int l, int r) {
    if (!u) return;
    if (l == r) { massAt[l] = sumv[u]; return; }
    pushdown(u);
    int mid = (l + r) >> 1;
    collect(lc[u], l, mid);
    collect(rc[u], mid + 1, r);
}

static char obuf[CHUNK + 64];
static int opos = 0;
static inline void oput(long long v) {
    if (opos >= CHUNK) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    char t[24]; int k = 0;
    if (v == 0) t[k++] = '0';
    while (v > 0) { t[k++] = (char)('0' + v % 10); v /= 10; }
    while (k > 0) obuf[opos++] = t[--k];
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) {
        int f;
        if (scanf("%d", &f) != 1) return 0;
        if (f == 0) continue;
        if (c1[f] == 0) c1[f] = i; else c2[f] = i;
    }
    long long inv10000;
    {
        long long base = 10000 % MOD, e = MOD - 2, r = 1;
        while (e) { if (e & 1) r = r * base % MOD; base = base * base % MOD; e >>= 1; }
        inv10000 = r;
    }
    static long long vals[MAXN];
    int K = 0;
    for (int i = 1; i <= n; ++i) {
        long long x;
        if (scanf("%lld", &x) != 1) return 0;
        if (c1[i] == 0) { wval[i] = x; vals[K++] = x; }
        else pval[i] = (int)(x % MOD * inv10000 % MOD);
    }
    sort(vals, vals + K);
    K = (int)(unique(vals, vals + K) - vals);
    for (int i = 1; i <= n; ++i)
        if (c1[i] == 0)
            wval[i] = (int)(lower_bound(vals, vals + K, wval[i]) - vals) + 1;

    int cnt = 0;
    order_[++cnt] = 1;
    for (int i = 1; i <= cnt; ++i) {
        int u = order_[i];
        if (c1[u]) order_[++cnt] = c1[u];
        if (c2[u]) order_[++cnt] = c2[u];
    }
    for (int i = cnt; i >= 1; --i) {
        int u = order_[i];
        if (c1[u] == 0) root_[u] = insertPath(1, K, (int)wval[u]);
        else if (c2[u] == 0) root_[u] = root_[c1[u]];
        else root_[u] = mergeTrees(root_[c1[u]], root_[c2[u]], 1, K, 0, 0, pval[u]);
    }
    collect(root_[1], 1, K);
    long long ans = 0;
    for (int j = 1; j <= K; ++j) {
        long long d = massAt[j];
        if (!d) continue;
        long long term = (long long)j % MOD * (vals[j - 1] % MOD) % MOD * d % MOD * d % MOD;
        ans += term;
        if (ans >= (long long)MOD * MOD) ans %= MOD;
    }
    ans %= MOD;
    oput(ans);
    obuf[opos++] = '\n';
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
