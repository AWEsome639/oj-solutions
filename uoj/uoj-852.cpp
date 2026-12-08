// UOJ 852 【JOISC2023】合唱  Chorus
// 结论：目标串 T 可分成 K 首曲子 (每首 A^m B^m) 当且仅当
//   令 beta_T(u)=第 (u+1) 个 B 之前的 A 个数 (u=0..N-1)，t_r=#{u: beta(u)<r}
//   存在 0=u_0<u_1<...<u_K=N 使 beta_T(u_j) >= u_{j+1}
// 最小相邻交换数 = sum_{u} |beta_T(u)-beta_S(u)|，且最优 beta_T(u)=max(beta_S(u), 阶梯)
// => 答案 = min 把 [0,N) 切成恰好 K 段 { sum_{u in 段} (段右端点 - beta_S(u))^+ }
// 该代价函数满足 Monge 性 => ans(K) 离散凸 => 用 Lagrange(Aliens) + O(N) DP(CHT + 单调队列)
#include <cstdio>
#include <cstring>
#include <algorithm>

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 1000005;
static int N, K;
static int beta_[MAXN];
static ll P[MAXN];
static int tarr[MAXN];

static ll G[MAXN];
static int C[MAXN];
static int fq[MAXN];
static int fh, ft;

struct Line { ll m, b; int id; };
static Line H[MAXN];
static int hsz, head;

static inline bool bad(const Line &a, const Line &b, const Line &c) {
    // slopes strictly decreasing (m: -2l, l increasing)
    return (lll)(b.b - a.b) * (lll)(b.m - c.m) >= (lll)(c.b - b.b) * (lll)(a.m - b.m);
}
static inline ll val(const Line &L, ll x) { return L.m * x + L.b; }

static void runDP(ll lambda, ll &outVal, ll &outCnt) {
    ll lam = 2LL * lambda + 1;
    G[0] = 0; C[0] = 0;
    hsz = 0; head = 0; fh = 0; ft = 0;
    int added = 0;
    for (int r = 1; r <= N; r++) {
        int tr = tarr[r];
        int c = (tr < r) ? tr : r;
        while (added < c) {
            Line ln; ln.m = -2LL * added; ln.b = G[added] + 2LL * P[added]; ln.id = added;
            while (hsz - head >= 2 && bad(H[hsz - 2], H[hsz - 1], ln)) hsz--;
            H[hsz++] = ln;
            added++;
        }
        if (r - 1 >= tr) {
            while (ft - fh >= 1) {
                int q = fq[ft - 1];
                if (G[q] > G[r - 1] || (G[q] == G[r - 1] && C[q] > C[r - 1])) ft--; else break;
            }
            fq[ft++] = r - 1;
        }
        while (fh < ft && fq[fh] < tr) fh++;

        ll bv = 0; int bid = -1;
        if (fh < ft) { bv = G[fq[fh]]; bid = fq[fh]; }
        if (hsz - head > 0) {
            while (head + 1 < hsz) {
                ll v1 = val(H[head], r), v2 = val(H[head + 1], r);
                if (v2 < v1 || (v2 == v1 && C[H[head + 1].id] < C[H[head].id])) head++;
                else break;
            }
            ll v = val(H[head], r) + 2LL * ((ll)r * c - P[c]);
            int id = H[head].id;
            if (bid < 0 || v < bv || (v == bv && C[id] < C[bid])) { bv = v; bid = id; }
        }
        G[r] = lam + bv;
        C[r] = C[bid] + 1;
    }
    outVal = G[N]; outCnt = C[N];
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 1;
    static char s[2 * MAXN + 5];
    if (scanf("%s", s) != 1) return 1;
    int cntA = 0, u = 0;
    for (int i = 0; i < 2 * N; i++) {
        if (s[i] == 'A') cntA++;
        else if (u < N) beta_[u++] = cntA;
    }
    P[0] = 0;
    for (int i = 0; i < N; i++) P[i + 1] = P[i] + beta_[i];
    for (int r = 1; r <= N; r++) {
        int lo = 0, hi = N;
        while (lo < hi) { int mid = (lo + hi) >> 1; if (beta_[mid] >= r) hi = mid; else lo = mid + 1; }
        tarr[r] = lo;
    }
    ll v, b;
    ll lo = 0, hi = (ll)N * (ll)N;
    while (lo < hi) {
        ll mid = (lo + hi) >> 1;
        runDP(mid, v, b);
        if (b <= (ll)K) hi = mid; else lo = mid + 1;
    }
    runDP(lo, v, b);
    ll cost = (v - (2LL * lo + 1) * b) / 2;
    ll ans = cost + lo * (b - (ll)K);
    printf("%lld\n", ans);
    return 0;
}
