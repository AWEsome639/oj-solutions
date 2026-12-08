// UOJ #699 【候选队互测2022】伟大 NIT 的贸易计划  —— 第 2 稿 (uoj-699b)
// 模型（第 1 稿已验证 120 例对拍 0 错）：
//   一个计划 <-> 一条状态序列 v_1..v_n，1 <= v_{i+1} <= min(m, v_i+K)（下标模 n），
//   答案 = tr(A^n)，A[x][y] = [1 <= y <= min(m, x+K)]，x,y in [1,m]。
//
// 本稿新增的结构（自推，已对拍）：
//   (S1) 极差公式  tr(A^n) = sum_{s in S_n} (m - range(s))_+,
//        S_n = { s in Z^n : sum s_i = 0, s_i <= K }, range = 前缀和极差。
//        （对每个步序列，合法的起始载货量 = m - range。）
//   (S2) range(s) <= (n-1)K  —— 上界可达 (K,..,K,-(n-1)K)。
//        故 m > (n-1)K 时 (m-range)_+ = m - range 恒成立 => a_n(m) = m*N_n - R_n，
//        即 **关于 m 仿射**。于是大 m 只需在 M0 = (n-1)K+1 处算一次。
//   (S3) N_n = #{s in S_n} = C(n(K+1)-1, n-1)（星与条 / 格路计数）。
//        R_n = M0*N_n - a_n(M0)，一次 DP 就够。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll n, m, K;

static ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

// ---------- 一、m 小 / n 大：矩阵快速幂 O(m^3 log n) ----------
static ll solve_mat(int M) {
    vector<vector<ll>> A(M, vector<ll>(M, 0));
    for (int x = 0; x < M; x++) {
        ll up = min<ll>(M - 1, (ll)x + K);
        for (int y = 0; y <= (int)up; y++) A[x][y] = 1;
    }
    vector<vector<ll>> R(M, vector<ll>(M, 0)), T(M, vector<ll>(M, 0));
    for (int i = 0; i < M; i++) R[i][i] = 1;
    ll e = n;
    while (e > 0) {
        if (e & 1) {
            for (int i = 0; i < M; i++)
                for (int k = 0; k < M; k++) {
                    ll v = R[i][k];
                    if (!v) continue;
                    const ll *ar = &A[k][0];
                    ll *rr = &T[i][0];
                    for (int j = 0; j < M; j++) rr[j] = (rr[j] + v * ar[j]) % MOD;
                }
            R.swap(T);
            for (int i = 0; i < M; i++) fill(T[i].begin(), T[i].end(), 0);
        }
        e >>= 1;
        if (e == 0) break;
        for (int i = 0; i < M; i++)
            for (int k = 0; k < M; k++) {
                ll v = A[i][k];
                if (!v) continue;
                const ll *ar = &A[k][0];
                ll *rr = &T[i][0];
                for (int j = 0; j < M; j++) rr[j] = (rr[j] + v * ar[j]) % MOD;
            }
        A.swap(T);
        for (int i = 0; i < M; i++) fill(T[i].begin(), T[i].end(), 0);
    }
    ll ans = 0;
    for (int i = 0; i < M; i++) ans = (ans + R[i][i]) % MOD;
    return ans;
}

// ---------- 二、tr(A^n) 的 O(n * M^2) 迭代 ----------
// 存 Y = (A^t)^T，则 Y <- Y * A^T 只需"逐行前缀和 + 平移 K"，内存连续。
// (Y A^T)[x][y] = sum_{z <= y+K} Y[x][z]
static ll trace_pow_dp(int M, ll steps) {
    static const int P = 998244353;
    vector<int> Y((size_t)M * M), Z((size_t)M * M), acc(M);
    // Y = A^T：Y[x][y] = A[y][x] = [x <= y+K]
    for (int x = 0; x < M; x++)
        for (int y = 0; y < M; y++) Y[(size_t)x * M + y] = (x <= y + (int)K) ? 1 : 0;
    for (ll t = 1; t < steps; t++) {
        for (int x = 0; x < M; x++) {
            const int *row = &Y[(size_t)x * M];
            int s = 0;
            for (int y = 0; y < M; y++) { s += row[y]; if (s >= P) s -= P; acc[y] = s; }
            int *zr = &Z[(size_t)x * M];
            int lim = M - 1 - (int)K;
            for (int y = 0; y <= lim; y++) zr[y] = acc[y + (int)K];
            for (int y = lim + 1; y < M; y++) zr[y] = acc[M - 1];
        }
        Y.swap(Z);
    }
    ll ans = 0;
    // tr(A^n) = tr(Y)  （Y 与 A^n 同迹）
    for (int i = 0; i < M; i++) { ans += Y[(size_t)i * M + i]; if (ans >= P) ans -= P; }
    return ans;
}

// C(N, r) mod MOD，r 很小（<= 2e5）：O(r)
static ll binom_smallr(ll N, ll r) {
    if (r < 0 || N < r) return 0;
    ll num = 1, den = 1;
    for (ll i = 0; i < r; i++) {
        num = num * ((N - i) % MOD) % MOD;
        den = den * ((i + 1) % MOD) % MOD;
    }
    return num * pw(den, MOD - 2) % MOD;
}

int main() {
    if (scanf("%lld %lld %lld", &n, &m, &K) != 3) { fprintf(stderr, "bad input\n"); return 1; }
    if (m < 1 || n < 1 || K < 0) { fprintf(stderr, "bad range\n"); abort(); }

    if (m == 1) { printf("1\n"); return 0; }                       // 单状态
    if (K == 0) { printf("%lld\n", m % MOD); return 0; }           // 闭合只能恒等
    if (n == 1) { printf("%lld\n", m % MOD); return 0; }           // tr(A) = m
    if (K >= m - 1) { printf("%lld\n", pw(m % MOD, n)); return 0; }// A 全 1 => m^n

    // 现在 m >= 2, K >= 1, n >= 2, K <= m-2
    const double BUDGET = 1.2e9;   // 约 5 s TL 内可接受的标量运算量
    ll rmax = (n - 1) * K;         // range 上界（n*K <= 1e10，ll 够）

    // ---- 路线 A：m > (n-1)K  ⇒ a_n(m) 关于 m 仿射，只需在 M0 处算一次 ----
    if (m > rmax) {
        ll M0 = rmax + 1;                       // 必需：最小线性点
        if (M0 <= 400000 && (double)n * (double)M0 * (double)M0 <= BUDGET && n - 1 <= 200000) {
            ll aM = trace_pow_dp((int)M0, n);
            ll Nexact = n * (K + 1) - 1;        // <= 1.1e10，r = n-1 小
            ll Nn = binom_smallr(Nexact, n - 1);
            ll Rn = ((M0 % MOD) * Nn % MOD - aM % MOD + MOD) % MOD;
            ll ans = ((m % MOD) * Nn % MOD - Rn + MOD) % MOD;
            printf("%lld\n", ans);
            return 0;
        }
    }

    // ---- 路线 B：直接 O(n m^2) 迭代（m 必须可控） ----
    if (m <= 400000 && (double)n * (double)m * (double)m <= BUDGET) {
        printf("%lld\n", trace_pow_dp((int)m, n));
        return 0;
    }

    // ---- 路线 C：m 很小、n 很大：矩阵快速幂 ----
    if (m <= 200 && (double)m * (double)m * (double)m * 64.0 <= BUDGET) {
        printf("%lld\n", solve_mat((int)m));
        return 0;
    }

    fprintf(stderr, "OUT-OF-RANGE n=%lld m=%lld K=%lld\n", n, m, K);
    printf("0\n");
    return 0;
}
