// UOJ #833 【CSP-S 2023】种树
// 二分答案 T + 每个点算最晚种植日 L_i + Lawler 逆序贪心(对已有后代的点里取 L 最大者放最后)
#include <cstdio>
#include <cmath>

typedef long long ll;
typedef __int128 i128;

static const int MAXN = 100005;

static int n;
static ll A[MAXN], B[MAXN], C[MAXN];
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
static int par[MAXN], deg[MAXN], rem[MAXN], Lv[MAXN];
static int q[MAXN];
static ll heapv[MAXN];
static int hsz;

// ---- fast input ----
static char ibuf[1 << 25];
static int ilen, ipos;
static void readAll() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ipos = 0;
}
static bool readInt(ll &out) {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    if (ipos >= ilen) return false;
    bool neg = false;
    if (ibuf[ipos] == '-') { neg = true; ipos++; }
    ll v = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        v = v * 10 + (ibuf[ipos] - '0');
        ipos++;
    }
    out = neg ? -v : v;
    return true;
}

static inline i128 fm(ll P, ll c, ll m) {  // f(m) = -c*m^2 + P*m
    return (i128)P * m - (i128)c * m * m;
}

// 最晚种植日 d in [1,T]: 从 d 到 T 每天的增量 max(b+c*t,1) 之和 >= a
// 无解返回 0
static int latest(ll a, ll b, ll c, ll T) {
    ll K;  // t <= K 时 b+c*t >= 1, t > K 时增量恒为 1
    if (c >= 0) {
        K = T;
    } else {
        ll nc = -c;
        K = (b - 1) / nc;
        if (K > T) K = T;
    }
    // d > K 的区间: S(d) = T-d+1
    if (a <= (i128)T - K) {
        return (int)(T - a + 1);
    }
    if (K <= 0) return 0;
    ll P = 2 * b + c * (2 * K + 1);
    i128 RHS = (i128)2 * ((i128)a - ((i128)T - (i128)K));
    if (fm(P, c, K) < RHS) return 0;   // 连第 1 天种都来不及
    ll m;
    if (fm(P, c, 1) >= RHS) {
        m = 1;
    } else {
        // 用 double 估根（只用 ll 转 double，避免 i128->浮点 的 libgcc 调用）；
        // 估偏了由下面的精确校验 + 二分兜底保证正确
        double Rd = (double)(ll)RHS, Pd = (double)P, Cd = (double)c;
        double Dd = Pd * Pd - 4.0 * Cd * Rd;
        if (Dd < 0) Dd = 0;
        double sq = sqrt(Dd);
        double den = Pd + sq;
        double est = (den > 0) ? (2.0 * Rd / den) : 1.0;
        if (!(est <= (double)K)) m = K;
        else if (est < 1.0) m = 1;
        else m = (ll)est;
        int guard = 0;
        while (m > 1 && fm(P, c, m - 1) >= RHS && guard++ < 100) m--;
        guard = 0;
        while (m <= K && fm(P, c, m) < RHS && guard++ < 100) m++;
        if (m > K) {  // 估计失准时退回二分
            ll lo = 1, hi = K;
            while (lo < hi) {
                ll mid = (lo + hi) >> 1;
                if (fm(P, c, mid) >= RHS) hi = mid; else lo = mid + 1;
            }
            m = lo;
        }
        if (fm(P, c, m) < RHS || (m > 1 && fm(P, c, m - 1) >= RHS)) {
            ll lo = 1, hi = K;
            while (lo < hi) {
                ll mid = (lo + hi) >> 1;
                if (fm(P, c, mid) >= RHS) hi = mid; else lo = mid + 1;
            }
            m = lo;
        }
    }
    return (int)(K - m + 1);
}

// ---- max-heap on packed key (L << 20 | node) ----
static inline void hpush(ll v) {
    int i = ++hsz;
    heapv[i] = v;
    while (i > 1 && heapv[i] > heapv[i >> 1]) {
        ll t = heapv[i]; heapv[i] = heapv[i >> 1]; heapv[i >> 1] = t;
        i >>= 1;
    }
}
static inline ll hpop() {
    ll r = heapv[1];
    heapv[1] = heapv[hsz--];
    int i = 1;
    for (;;) {
        int l = i << 1, rr = l | 1, big = i;
        if (l <= hsz && heapv[l] > heapv[big]) big = l;
        if (rr <= hsz && heapv[rr] > heapv[big]) big = rr;
        if (big == i) break;
        ll t = heapv[i]; heapv[i] = heapv[big]; heapv[big] = t;
        i = big;
    }
    return r;
}

static bool check(ll T) {
    for (int i = 1; i <= n; i++) {
        int L = latest(A[i], B[i], C[i], T);
        if (L <= 0) return false;
        Lv[i] = L;
        rem[i] = deg[i] - (i == 1 ? 0 : 1);
    }
    hsz = 0;
    for (int i = 1; i <= n; i++)
        if (rem[i] == 0) hpush(((ll)Lv[i] << 20) | i);
    for (int day = n; day >= 1; day--) {
        if (hsz == 0) return false;
        ll key = hpop();
        int u = (int)(key & 0xFFFFF);
        if ((key >> 20) < day) return false;   // 该点最晚只能种到第 L 天，来不及
        if (u != 1) {
            int p = par[u];
            if (--rem[p] == 0) hpush(((ll)Lv[p] << 20) | p);
        }
    }
    return true;
}

int main() {
    readAll();
    ll t;
    if (!readInt(t)) return 0;
    n = (int)t;
    for (int i = 1; i <= n; i++) {
        readInt(A[i]); readInt(B[i]); readInt(C[i]);
    }
    for (int i = 1; i <= n; i++) head[i] = 0;
    ecnt = 0;
    for (int i = 1; i < n; i++) {
        ll u, v;
        readInt(u); readInt(v);
        int a = (int)u, b = (int)v;
        to[++ecnt] = b; nxt[ecnt] = head[a]; head[a] = ecnt;
        to[++ecnt] = a; nxt[ecnt] = head[b]; head[b] = ecnt;
    }
    // 以 1 为根
    for (int i = 1; i <= n; i++) { deg[i] = 0; par[i] = 0; }
    for (int i = 1; i <= ecnt; i++) deg[to[i]]++;   // deg = 度数(边计数)
    int qh = 1, qt = 0;
    par[1] = 0;
    q[++qt] = 1;
    {
        static char vis[MAXN];
        for (int i = 0; i <= n; i++) vis[i] = 0;
        vis[1] = 1;
        while (qh <= qt) {
            int u = q[qh++];
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (!vis[v]) { vis[v] = 1; par[v] = u; q[++qt] = v; }
            }
        }
    }
    ll lo = n, hi = 1000000000LL;
    if (!check(hi)) { printf("%lld\n", hi); return 0; }  // 题面保证不会发生
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
