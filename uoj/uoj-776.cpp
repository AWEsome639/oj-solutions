// UOJ #776 【CSP-S 2022】数据传输
// n,Q<=2e5, k<=3: choose sequence s=c1,...,cm=t with consecutive tree-distance <=k, minimize sum v.
// DP along path: dp[j] = min cost, last selected node at distance j (0..k-1) behind current node.
// Per-node transition T(v): T[i][0]=v (select), T[j][j+1]=0 (skip). Answer = (e0*T(p1)*...*T(pL))[0] + v[s],
// where p1..pL are path nodes excluding s (t included). T depends only on v, so order = path order.
// HLD + iterative segment tree of min-plus matrices (forward & reversed product).
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <functional>
#include <climits>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <utility>

using namespace std;
typedef long long ll;

static const int MAXN = 200005;
static const ll INF = (ll)1e18;

static int N, Q, KK;
static int v[MAXN];
static vector<int> adj[MAXN];
static int par_[MAXN], dep_[MAXN], sz_[MAXN], heavy_[MAXN], hd_[MAXN], ps_[MAXN], revps[MAXN];
static int ord_[MAXN];
static ll prefsum[MAXN];

template <int K> struct Mat { ll a[K][K]; };

template <int K> static inline Mat<K> IDm() {
    Mat<K> I;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) I.a[i][j] = (i == j) ? 0 : INF;
    return I;
}

template <int K> static inline Mat<K> mulM(const Mat<K> &A, const Mat<K> &B) {
    Mat<K> C;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) {
            ll best = INF;
            for (int t = 0; t < K; t++) {
                ll x = A.a[i][t], y = B.a[t][j];
                if (x >= INF || y >= INF) continue;
                ll s = x + y;
                if (s < best) best = s;
            }
            C.a[i][j] = best;
        }
    return C;
}

template <int K> static inline Mat<K> Tmat(ll val) {
    Mat<K> T;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) T.a[i][j] = INF;
    for (int i = 0; i < K; i++) T.a[i][0] = val;
    for (int j = 0; j + 1 < K; j++) T.a[j][j + 1] = 0;
    return T;
}

template <int K> struct Seg {
    int sz;
    vector<Mat<K> > f, b;
    void init(int n_, const vector<Mat<K> > &leaf) {
        sz = 1;
        while (sz < n_) sz <<= 1;
        f.assign(2 * sz, IDm<K>());
        b.assign(2 * sz, IDm<K>());
        for (int i = 0; i < n_; i++) { f[sz + i] = leaf[i]; b[sz + i] = leaf[i]; }
        for (int i = sz - 1; i >= 1; i--) {
            f[i] = mulM<K>(f[2 * i], f[2 * i + 1]);
            b[i] = mulM<K>(b[2 * i + 1], b[2 * i]);
        }
    }
    inline void query(int l, int r, Mat<K> &F, Mat<K> &B) const {  // inclusive, 0<=l<=r<n
        Mat<K> lf = IDm<K>(), lb = IDm<K>(), rf = IDm<K>(), rb = IDm<K>();
        int lo = l + sz, hi = r + sz + 1;
        while (lo < hi) {
            if (lo & 1) { lf = mulM<K>(lf, f[lo]); lb = mulM<K>(b[lo], lb); lo++; }
            if (hi & 1) { hi--; rf = mulM<K>(f[hi], rf); rb = mulM<K>(rb, b[hi]); }
            lo >>= 1; hi >>= 1;
        }
        F = mulM<K>(lf, rf);
        B = mulM<K>(lb, rb);
    }
};

// product over nodes strictly between u (descendant) and w (strict ancestor), order u->w
template <int K> static Mat<K> qUp(const Seg<K> &seg, int u, int w) {
    Mat<K> res = IDm<K>();
    int x = u;
    bool first = true;
    while (hd_[x] != hd_[w]) {
        int l = ps_[hd_[x]], r = ps_[x] - (first ? 1 : 0);
        if (l <= r) { Mat<K> F, B; seg.query(l, r, F, B); res = mulM<K>(res, B); }
        x = par_[hd_[x]];
        first = false;
    }
    int l = ps_[w] + 1, r = ps_[x] - (first ? 1 : 0);
    if (l <= r) { Mat<K> F, B; seg.query(l, r, F, B); res = mulM<K>(res, B); }
    return res;
}

// product over path nodes child(w)..t inclusive, order top->bottom; w strict ancestor of t
template <int K> static Mat<K> qDown(const Seg<K> &seg, int w, int t) {
    static int pl[MAXN], pr_[MAXN];
    int cnt = 0, x = t;
    while (hd_[x] != hd_[w]) {
        pl[cnt] = ps_[hd_[x]]; pr_[cnt] = ps_[x]; cnt++;
        x = par_[hd_[x]];
    }
    if (ps_[w] + 1 <= ps_[x]) { pl[cnt] = ps_[w] + 1; pr_[cnt] = ps_[x]; cnt++; }
    Mat<K> res = IDm<K>();
    for (int i = cnt - 1; i >= 0; i--) {
        Mat<K> F, B; seg.query(pl[i], pr_[i], F, B);
        res = mulM<K>(res, F);
    }
    return res;
}

static inline int lca_(int a, int b) {
    while (hd_[a] != hd_[b]) {
        if (dep_[hd_[a]] > dep_[hd_[b]]) a = par_[hd_[a]];
        else b = par_[hd_[b]];
    }
    return dep_[a] < dep_[b] ? a : b;
}

static void buildHLD() {
    par_[1] = 0; dep_[1] = 0;
    int cnt = 0;
    ord_[cnt++] = 1;
    for (int i = 0; i < cnt; i++) {
        int u = ord_[i];
        for (int j = 0; j < (int)adj[u].size(); j++) {
            int w = adj[u][j];
            if (w == par_[u]) continue;
            par_[w] = u; dep_[w] = dep_[u] + 1; ord_[cnt++] = w;
        }
    }
    for (int u = 1; u <= N; u++) { sz_[u] = 1; heavy_[u] = 0; }
    for (int i = N - 1; i >= 0; i--) {
        int u = ord_[i], bs = 0, bh = 0;
        for (int j = 0; j < (int)adj[u].size(); j++) {
            int w = adj[u][j];
            if (w == par_[u]) continue;
            sz_[u] += sz_[w];
            if (sz_[w] > bs) { bs = sz_[w]; bh = w; }
        }
        heavy_[u] = bh;
    }
    int cur = 0;
    for (int i = 0; i < N; i++) {
        int u = ord_[i];
        if (u == 1 || heavy_[par_[u]] != u)
            for (int x = u; x; x = heavy_[x]) { hd_[x] = u; ps_[x] = cur; revps[cur] = x; cur++; }
    }
}

template <int K> static void solveK() {
    vector<Mat<K> > leaf(N);
    for (int i = 0; i < N; i++) leaf[i] = Tmat<K>(v[revps[i]]);
    Seg<K> seg;
    seg.init(N, leaf);
    Mat<K> e0 = IDm<K>();  // row vector e0 disguised as matrix row 0
    for (int j = 1; j < K; j++) e0.a[0][j] = INF;
    // build output buffer
    static char *buf = (char *)malloc(1 << 23);
    int bp = 0;
    for (int qi = 0; qi < Q; qi++) {
        int s, t;
        if (scanf("%d %d", &s, &t) != 2) break;
        int w = lca_(s, t);
        Mat<K> P;
        if (w != s) { P = qUp<K>(seg, s, w); P = mulM<K>(P, Tmat<K>(v[w])); }
        else P = IDm<K>();
        P = mulM<K>(P, qDown<K>(seg, w, t));
        ll best = INF;
        for (int j = 0; j < K; j++) {
            ll x = e0.a[0][j];
            if (x >= INF || P.a[j][0] >= INF) continue;
            ll s2 = x + P.a[j][0];
            if (s2 < best) best = s2;
        }
        best += v[s];
        char tmp[24]; int len = 0;
        if (best == 0) tmp[len++] = '0';
        while (best > 0) { tmp[len++] = char('0' + (int)(best % 10)); best /= 10; }
        for (int q = len - 1; q >= 0; q--) buf[bp++] = tmp[q];
        buf[bp++] = '\n';
    }
    fwrite(buf, 1, bp, stdout);
}

int main() {
    if (scanf("%d %d %d", &N, &Q, &KK) != 3) return 0;
    for (int i = 1; i <= N; i++) scanf("%d", &v[i]);
    for (int i = 2; i <= N; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    buildHLD();
    if (KK == 1) {
        prefsum[1] = v[1];
        for (int i = 1; i < N; i++) { int u = ord_[i]; prefsum[u] = prefsum[par_[u]] + v[u]; }
        static char *buf = (char *)malloc(1 << 23);
        int bp = 0;
        for (int qi = 0; qi < Q; qi++) {
            int s, t;
            if (scanf("%d %d", &s, &t) != 2) break;
            int a = lca_(s, t);
            ll ans = prefsum[s] + prefsum[t] - 2 * prefsum[a] + v[a];
            char tmp[24]; int len = 0;
            while (ans > 0) { tmp[len++] = char('0' + (int)(ans % 10)); ans /= 10; }
            for (int q = len - 1; q >= 0; q--) buf[bp++] = tmp[q];
            buf[bp++] = '\n';
        }
        fwrite(buf, 1, bp, stdout);
        return 0;
    }
    if (KK == 2) solveK<2>();
    else solveK<3>();
    return 0;
}
