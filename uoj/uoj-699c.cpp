// UOJ #699 【候选队互测2022】伟大 NIT 的贸易计划 —— 第 3 稿 (uoj-699c)
// ---------------------------------------------------------------------------
// 模型（第 1/2 稿已对拍 120 例 0 错，本稿不变）：
//   计划 <-> 状态序列 v_1..v_n, 1 <= v_{i+1} <= min(m, v_i+K)  (下标模 n)
//   答案 = tr(A^n),  A[x][y] = [1 <= y <= min(m, x+K)] = [y <= x+K],  x,y in [1,m].
//
// 本稿的核心新结构（自己推的，已验证）：
//   令 J = 全 1 矩阵，Z = J - A，则 Z[x][y] = [y > x+K] 是**严格上三角**（幂零！）。
//   A = J - Z，J = 1*1^T 秩 1，det(I - tZ) = 1。
//   矩阵行列式引理 + tr/logdet 关系给出
//       det(I - tA) = 1 - t*C(-t),  C(x) = sum_{s>=0} c_s x^s,  c_s = C(m - sK, s+1)
//       sum_{n>=1} tr(A^n) t^n = -t*H'(t)/H(t),  H(t) = 1 - t*C(-t) = 1 - sum_s (-1)^s c_s t^{s+1}
//   记 h_0 = 1, h_j = (-1)^j c_{j-1}，则 F(t)=sum a_n t^n 满足 F*H = -t H'，逐项比较得
//       a_n = -( n*h_n + sum_{j=1}^{n-1} h_j * a_{n-j} )        （O(n^2)，对任意 m 都成立）
//   并且 c_s 的个数只有 D+1 = floor((m-1)/(K+1))+1 个：
//       det(lam I - A) = lam^{m-1-D} * q(lam),  deg q = D+1
//   ⇒ **非零特征值只有 D+1 个**（其余 m-1-D 个恰为 0），a_n 满足 D+1 阶常系数线性递推
//     （n > D+1 起），可用 Kitamasa 求 n 很大、m 不太大时的第 n 项。
//
// 复杂度：
//   n <= NLIM        : O(n^2) 直接递推（与 m 无关！）  -> 子任务 2/4/5
//   n 大, D+1<=DLIM  : O(D^2 log n) Kitamasa            -> 子任务 3（及 m 小的 6）
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll n, m, K;

static ll pw(ll b, ll e) {
    ll r = 1; b %= MOD; if (b < 0) b += MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

// h[0..lim]：h_0 = 1, h_j = (-1)^j * C(m-(j-1)K, j)   （j >= 1）
// c_s = C(m-sK, s+1)；c_s 在 s > D 之后全 0（整数判定 N < s+1）。
static void build_h(vector<ll>& h, int lim) {
    h.assign((size_t)lim + 1, 0);
    h[0] = 1;
    if (lim <= 0) return;
    vector<ll> fact(lim + 2), invfact(lim + 2);
    fact[0] = 1;
    for (int i = 1; i <= lim + 1; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[lim + 1] = pw(fact[lim + 1], MOD - 2);
    for (int i = lim; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    for (int s = 0; s <= lim - 1; s++) {
        ll N = m - (ll)s * K;
        if (N < (ll)s + 1) break;              // c_s = 0（后面也全 0）
        ll num = 1;
        for (ll i = 0; i <= s; i++) num = num * ((N - i) % MOD) % MOD;
        ll c = num * invfact[s + 1] % MOD;
        h[s + 1] = (s & 1) ? c : (MOD - c) % MOD;   // (-1)^{s+1}
    }
}

// 直接递推求 a_ix（ix <= NLIM）。返回 tr(A^ix)。
static ll solve_direct(ll ix) {
    int L = (int)ix;
    vector<ll> h; build_h(h, L);
    vector<ll> f((size_t)L + 1, 0);
    for (int i = 1; i <= L; i++) {
        ll s = (ll)i * h[i] % MOD;                  // i*h_i
        for (int j = 1; j < i; j++) {
            ll hj = h[j];
            if (!hj) continue;
            s += hj * f[i - j] % MOD;
            if (s >= (ll)MOD * MOD) s %= MOD;        // 防溢出（每步至多加一个 <MOD 的数）
        }
        f[i] = (MOD - s % MOD) % MOD;
    }
    return f[L];
}

// ---------------- Kitamasa：g_m = f_{m+1} 满足 d 阶常系数递推 ----------------
static int KD;
static vector<ll> KREC;      // x^d = sum_{k<d} KREC[k] x^k

static vector<ll> kit_mul(const vector<ll>& a, const vector<ll>& b) {
    int d = KD;
    vector<ll> t((size_t)2 * d - 1, 0);
    for (int i = 0; i < d; i++) {
        ll ai = a[i];
        if (!ai) continue;
        for (int j = 0; j < d; j++) {
            if (!b[j]) continue;
            t[i + j] = (t[i + j] + ai * b[j]) % MOD;
        }
    }
    for (int deg = 2 * d - 2; deg >= d; deg--) {
        ll c = t[deg];
        if (!c) continue;
        t[deg] = 0;
        for (int k = 0; k < d; k++) {
            if (!KREC[k]) continue;
            t[deg - d + k] = (t[deg - d + k] + c * KREC[k]) % MOD;
        }
    }
    t.resize((size_t)d);
    return t;
}

static ll solve_kitamasa() {
    ll D = (m - 1) / (K + 1);            // range 上界 / 多项式次数-1
    int d = (int)(D + 1);                // 非零特征值个数 = d
    vector<ll> h; build_h(h, d);         // h[0..d]
    vector<ll> f((size_t)d + 1, 0);      // f[0..d]
    for (int i = 1; i <= d; i++) {
        ll s = (ll)i * h[i] % MOD;
        for (int j = 1; j < i; j++) {
            if (!h[j]) continue;
            s += h[j] * f[i - j] % MOD;
            if (s >= (ll)MOD * MOD) s %= MOD;
        }
        f[i] = (MOD - s % MOD) % MOD;
    }
    if (n <= d) return f[(size_t)n];
    KD = d;
    KREC.assign((size_t)d, 0);
    for (int k = 0; k < d; k++) KREC[k] = h[d - k] ? (MOD - h[d - k]) % MOD : 0;
    vector<ll> res((size_t)d, 0), base((size_t)d, 0);
    res[0] = 1;                          // 多项式 1
    if (d == 1) base[0] = KREC[0];       // x mod (x - r) = r
    else base[1] = 1;                    // 多项式 x
    ll e = n - 1;                        // 求 g_{n-1} = f_n
    while (e > 0) {
        if (e & 1) res = kit_mul(res, base);
        base = kit_mul(base, base);
        e >>= 1;
    }
    ll ans = 0;
    for (int i = 0; i < d; i++) ans = (ans + res[i] * f[i + 1]) % MOD;
    return ans;
}

int main() {
    if (scanf("%lld %lld %lld", &n, &m, &K) != 3) { fprintf(stderr, "bad input\n"); return 1; }
    if (m < 1 || n < 1 || K < 0) { fprintf(stderr, "bad range\n"); abort(); }

    if (m == 1) { printf("1\n"); return 0; }                        // 单状态
    if (K == 0) { printf("%lld\n", m % MOD); return 0; }            // A 下三角全 1 => 特征值全 1
    if (n == 1) { printf("%lld\n", m % MOD); return 0; }            // tr(A) = m
    if (K >= m - 1) { printf("%lld\n", pw(m % MOD, n)); return 0; } // A 全 1 => m^n

    const int NLIM = 12000;      // O(n^2)
    const int DLIM = 1500;       // O(d^2 log n)

    if (n <= (ll)NLIM) { printf("%lld\n", solve_direct(n)); return 0; }

    ll D = (m - 1) / (K + 1);
    if (D + 1 <= (ll)DLIM) { printf("%lld\n", solve_kitamasa()); return 0; }

    fprintf(stderr, "OUT-OF-RANGE n=%lld m=%lld K=%lld (D+1=%lld)\n", n, m, K, D + 1);
    printf("0\n");
    return 0;
}
