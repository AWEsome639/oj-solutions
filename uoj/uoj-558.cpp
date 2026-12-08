// UOJ #558 【NOI2020】美食家
// 标准 IO（无 grader/头文件），有 main。max-plus 矩阵快速幂，状态数 5n。
//
// 建模：一次“到达”是唯一能产生愉悦值的事件。
// 状态 A_u   : 第 d 天恰好抵达城市 u（已结算 c_u）
// 状态 P_{u,r}: 正在前往 u 的路上，还剩 r 天到达（r=1..4）
// 一天一步的转移：
//   A_u --(边 u->v, w)-->  P_{v,w-1} (w>=2, 权 0)   或  A_v (w==1, 权 c_v)
//   P_{u,r} --(r>=2)--> P_{u,r-1} (权 0)；P_{u,1} --> A_u (权 c_u)
// 第 0 天在 1 号城：v[A_1]=c_1，答案 v[A_1] 在第 T 天。
// 美食节 (t,x,y)：在 t 时刻给 A_x 加 y（“恰好在城市 x”只能是当天到达）。
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <utility>
#include <algorithm>

typedef long long ll;

static const ll NEG = -(1LL << 60);
static const ll NEG2 = NEG / 2;
static const int MAXN = 50;
static const int MAXS = 250;   // 5 * 50
static const int MAXB = 32;

static int n, m, K;
static ll T;
static int S;
static int cst[MAXN];
static int eu[505], ev[505], ew[505];
static ll ft[205];
static int fx[205];
static ll fy[205];
static int ord[205];

static ll pw[MAXB][MAXS * MAXS];
static ll buf[MAXS * MAXS];
static ll v0[MAXS], v1[MAXS];

static inline void matmul(const ll * __restrict A, const ll * __restrict B,
                          ll * __restrict C, int N) {
    for (int i = 0; i < N; ++i) {
        ll * __restrict ci = C + (size_t)i * N;
        const ll * __restrict ai = A + (size_t)i * N;
        for (int j = 0; j < N; ++j) ci[j] = NEG;
        for (int k = 0; k < N; ++k) {
            const ll a = ai[k];
            if (a <= NEG2) continue;
            const ll * __restrict bk = B + (size_t)k * N;
            for (int j = 0; j < N; ++j) {
                const ll s = a + bk[j];
                if (s > ci[j]) ci[j] = s;
            }
        }
    }
}

static inline void vecmul(const ll * __restrict v, const ll * __restrict A,
                          ll * __restrict out, int N) {
    for (int j = 0; j < N; ++j) out[j] = NEG;
    for (int i = 0; i < N; ++i) {
        const ll vi = v[i];
        if (vi <= NEG2) continue;
        const ll * __restrict ai = A + (size_t)i * N;
        for (int j = 0; j < N; ++j) {
            const ll s = vi + ai[j];
            if (s > out[j]) out[j] = s;
        }
    }
}

int main() {
    if (scanf("%d %d %lld %d", &n, &m, &T, &K) != 4) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &cst[i]);
    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &eu[i], &ev[i], &ew[i]);
        --eu[i]; --ev[i];            // 城编号 1-based -> 状态 0-based
    }
    for (int i = 0; i < K; ++i) {
        scanf("%lld %d %lld", &ft[i], &fx[i], &fy[i]);
        --fx[i];
    }

    S = 5 * n;
    // 状态编号：A_u = u；P(u,r) = n + 4u + (r-1)
    ll *M = pw[0];
    for (int i = 0; i < S * S; ++i) M[i] = NEG;
#define AA(u) (u)
#define PP(u, r) (n + 4 * (u) + ((r) - 1))
    for (int i = 0; i < m; ++i) {
        int u = eu[i], v = ev[i], w = ew[i];
        if (w == 1) {
            ll &d = M[(size_t)AA(u) * S + AA(v)];
            if (cst[v] > d) d = cst[v];
        } else {
            ll &d = M[(size_t)AA(u) * S + PP(v, w - 1)];
            if (0 > d) d = 0;
        }
    }
    for (int u = 0; u < n; ++u) {
        for (int r = 2; r <= 4; ++r) {
            ll &d = M[(size_t)PP(u, r) * S + PP(u, r - 1)];
            if (0 > d) d = 0;
        }
        ll &d = M[(size_t)PP(u, 1) * S + AA(u)];
        if (cst[u] > d) d = cst[u];
    }
#undef AA
#undef PP

    // pw[b] = M^(2^b)
    int nb = 1;
    while ((1LL << nb) <= T && nb < MAXB) {
        matmul(pw[nb - 1], pw[nb - 1], buf, S);
        memcpy(pw[nb], buf, sizeof(ll) * (size_t)S * S);
        ++nb;
    }

    // 按时间排序美食节
    for (int i = 0; i < K; ++i) ord[i] = i;
    std::sort(ord, ord + K, [](int a, int b) { return ft[a] < ft[b]; });

    ll *v = v0, *w = v1;
    for (int i = 0; i < S; ++i) v[i] = NEG;
    v[0] = cst[0];   // 第 0 天在城市 1

    ll prev = 0;
    int p = 0;
    while (p < K) {
        ll t = ft[ord[p]];
        ll d = t - prev;
        for (int b = 0; d > 0; ++b, d >>= 1)
            if (d & 1) { vecmul(v, pw[b], w, S); std::swap(v, w); }
        // 同一时刻的多个美食节（题面说互不相同，稳妥起见一起加）
        int q = p;
        while (q < K && ft[ord[q]] == t) ++q;
        for (int i = p; i < q; ++i) {
            int st = fx[ord[i]];
            if (v[st] > NEG2) v[st] += fy[ord[i]];
        }
        prev = t;
        p = q;
    }
    ll d = T - prev;
    for (int b = 0; d > 0; ++b, d >>= 1)
        if (d & 1) { vecmul(v, pw[b], w, S); std::swap(v, w); }

    ll ans = v[0];
    printf("%lld\n", ans > NEG2 ? ans : -1);
    return 0;
}
