// UOJ #204 【APIO2016】Boat
//
// 做法：值域离散化 + 组合数 DP
// ---------------------------------------------------------------
// 每个学校的取值集合是 {0} ∪ [a_i, b_i]。把所有 a_i 与 b_i+1 离散化，
// 得到 m 个相邻小区间 [x_j, x_{j+1})，长度 L_j（同一区间内的取值个数）。
// 参赛学校的取值严格递增 ⇒ 它们所在的区间编号单调不减，且落在一个
// 区间 j 内的那批参赛学校（"块"）取的是 L_j 个值里互不相同的若干个 ⇒
// 若块大小为 t，则取法 C(L_j, t) 种。块内的学校编号可以不连续
// （中间夹着不参赛的学校）。
//
// 记 H[p] = 前 p 个学校、所有参赛取值都 < x_j 的方案数
//           （即参赛者全落在更靠左的区间里；全 0 也算 1 种）。
// 对固定区间 j，把覆盖该区间的学校 c_1 < c_2 < ... < c_r 依次处理，
// 维护 E[t] = 已处理学校中所有大小为 t 的块的加权方案数之和，
// 其中块的权重就是 C(L_j, t)（用 w[t] = (L_j - t + 1)/t 逐项递推）。
// 学校 c_s 作为块的最后一所学校时：
//      f[c_s] = H[c_s - 1] * w[1] + Σ_{t>=1} E[t] * w[t+1]
// 即"它自己单独成块"（前缀必须全 < x_j）或"接在某个已有块后面"。
// 然后 E[t+1] += E[t] * w[t+1]，E[1] += H[c_s - 1] * w[1]。
// 处理完区间 j 后：H[p] += Σ_{q<=p} f[q]。
// 答案 = Σ f[i] （题目要求至少有一艘船参赛，全 0 方案不计）。
//
// 复杂度 O(m*n + Σ_j r_j^2)，n <= 500，稳过 1s。
#include <cstdio>
#include <algorithm>

typedef long long ll;

static const int MAXN = 505;
static const int MAXM = 1010;
static const int MOD = 1000000007;

static int n, m;
static ll a[MAXN], b[MAXN];
static ll xs[MAXM];
static ll H[MAXN];
static ll f[MAXN];
static ll w[MAXN];
static ll E[MAXN];
static ll invn[MAXN];

int main() {
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    int cnt = 0;
    for (int i = 1; i <= n; ++i) {
        if (scanf("%lld %lld", &a[i], &b[i]) != 2) return 0;
        xs[cnt++] = a[i];
        xs[cnt++] = b[i] + 1;
    }
    std::sort(xs, xs + cnt);
    cnt = (int)(std::unique(xs, xs + cnt) - xs);
    m = cnt - 1;  // 小区间个数

    invn[1] = 1;
    for (int i = 2; i <= n; ++i)
        invn[i] = (ll)(MOD - MOD / i) * invn[MOD % i] % MOD;

    for (int p = 0; p <= n; ++p) H[p] = 1;

    ll ans = 0;
    for (int j = 0; j < m; ++j) {
        const ll L = xs[j + 1] - xs[j];
        // w[t] = C(L, t) / C(L, t-1) = (L - t + 1) / t
        int wlim = (int)std::min(L, (ll)n);
        for (int t = 1; t <= wlim; ++t)
            w[t] = (L - t + 1) % MOD * invn[t] % MOD;
        for (int t = wlim + 1; t <= n; ++t) w[t] = 0;

        for (int i = 1; i <= n; ++i) f[i] = 0;
        for (int t = 1; t <= n; ++t) E[t] = 0;

        int r = 0;  // 已处理的覆盖该区间的学校数
        for (int i = 1; i <= n; ++i) {
            if (a[i] <= xs[j] && xs[j + 1] <= b[i] + 1) {
                ++r;
                ll start = H[i - 1];
                int lim = wlim - 1;                // 需要用到 w[t+1]
                if (lim > r - 1) lim = r - 1;
                ll fi = start * w[1] % MOD;
                for (int t = 1; t <= lim; ++t) {
                    fi += E[t] * w[t + 1] % MOD;
                    if (fi >= MOD) fi -= MOD;
                }
                f[i] = fi;
                ans += fi;
                if (ans >= MOD) ans -= MOD;
                for (int t = lim; t >= 1; --t) {
                    E[t + 1] = (E[t + 1] + E[t] * w[t + 1]) % MOD;
                }
                E[1] += start * w[1] % MOD;
                if (E[1] >= MOD) E[1] -= MOD;
            }
        }

        // H[p] <- H[p] + sum_{q<=p} f[q]
        ll run = 0;
        for (int p = 1; p <= n; ++p) {
            run += f[p];
            if (run >= MOD) run -= MOD;
            H[p] += run;
            if (H[p] >= MOD) H[p] -= MOD;
        }
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
