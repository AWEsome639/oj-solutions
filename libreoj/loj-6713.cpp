// LibreOJ #6713 「EC Final 2019」狄利克雷 k 次根 加强版
// 约束：2 <= n <= 1e6, 1 <= k < p = 998244353, g(1) = 1, 0 <= g(i) < p.
//
// ---------- 自己推导的算法（O(n log n)） ----------
// 记 * 为狄利克雷卷积，delta 为单位元（delta(1)=1）。以下所有函数只关心 1..n。
//
// (1) 理想 I = { f : f(1)=0 } 在截断环里幂零：u1*...*uj 的支撑满足 Omega(n) >= j，
//     而 Omega(n) <= floor(log2 n) <= 19，故 j > 19 时为零。于是
//     log_*(1+u) = sum_{j>=1} (-1)^{j+1} u^{*j}/j,  exp_*(u) = sum_{j>=0} u^{*j}/j!
//     都只有 <= 19 项，1/j! 可逆（j < p），log/exp 是 (I,+) 与 (1+I,*) 的互逆同构。
//     由此 f := exp_*( log_*(g) * k^{-1} ) 满足 f^k = g，且由 exp 的同构性解唯一。
//     因为 1 <= k < p 时 k 在 F_p 中可逆，**解一定存在**，所以题面的 "-1" 分支不可达
//     （程序不会输出 -1；这也不违反题意：它只要求"如果无解"才输出 -1）。
//
// (2) 直接按 (1) 做要 19 次卷积太慢。注意 Omega(n)（带重数的质因子个数）是**完全加性**
//     函数：Omega(ab) = Omega(a) + Omega(b)。定义算子 D(f)(n) = Omega(n) * f(n)，则
//         D(f*g)(n) = sum_{d|n} Omega(n) f(d) g(n/d)
//                   = sum_{d|n} (Omega(d) + Omega(n/d)) f(d) g(n/d)
//                   = (Df * g)(n) + (f * Dg)(n)，
//     即 D 是乘法法则成立的导子（这就是它为什么必须用 Omega，而不是 Omega 无关的 omega）。
//
// (3) 由 exp/log 的形式幂级数恒等式 D(exp_* u) = exp_*(u) * Du、D(log_* g) = Dg * g^{-1}：
//     * log 步：v = log_* g  =>  Dv = Dg * g^{-1}，即
//           v(1) = 0,  v(m) = (Dg * g^{-1})(m) / Omega(m)   (m >= 2)；
//       其中 g^{-1} 由 g * g^{-1} = delta 递推：g^{-1}(1)=1，g^{-1}(m) = -sum_{d|m, d<m} g^{-1}(d) g(m/d)。
//     * exp 步：f = exp_* u  =>  Df = f * Du，即
//           f(1) = 1,  Omega(m) f(m) = sum_{d|m} f(d) Du(m/d)
//                                    = Du(m) + sum_{d|m, 1<d<m} f(d) Du(m/d)，
//       故 f(m) = ( Du(m) + S(m) ) / Omega(m)，S(m) 为右边那个只含 d<m 的和，
//       从小到大递推时 S 可以"算完 f(d) 就把它对倍数的贡献加进去"地维护。
//
// (4) 取 u = v / k，则 Du = Dv / k = (Dg * g^{-1}) / k，于是
//         Du(m) = h(m) * k^{-1},   h := Dg * g^{-1}；
//     f(m) = (Du(m) + S(m)) * Omega(m)^{-1}。
//     Omega(m) <= 19 < p，故 Omega(m) 可逆。
//
// 复杂度：狄利克雷逆 + 一次卷积 + exp 递推，各 O(sum_{d} n/d) = O(n log n)，
//         n=1e6 时约 4e7 次模乘，实测 ~0.1s。
//
// 溢出与 UB 注意：所有模乘走 unsigned long long（乘积 < 2^60 < 2^64），
//                 加法后一次条件减法；没有对 int 做 >= 32 位的移位；k 用 u64 读入。

#include <bits/stdc++.h>
using namespace std;

typedef unsigned int u32;
typedef unsigned long long u64;

static const u32 MOD = 998244353u;

static inline u32 mulmod(u32 a, u32 b) { return (u32)((u64)a * b % MOD); }
static inline u32 addmod(u32 a, u32 b) {
    u32 s = a + b;
    return s >= MOD ? s - MOD : s;
}
static inline u32 powmod(u32 a, u64 e) {
    u32 r = 1u;
    while (e) {
        if (e & 1u) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

/* ---------------- 快速 IO ---------------- */
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (!ilen) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline bool readU64(u64 &x) {
    int c = gc();
    while (c >= 0 && (c < '0' || c > '9')) c = gc();
    if (c < 0) return false;
    u64 v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10u + (u64)(c - '0');
        c = gc();
    }
    x = v;
    return true;
}
static char obuf[1 << 20];
static size_t olen = 0;
static inline void flushOut() {
    if (olen) {
        fwrite(obuf, 1, olen, stdout);
        olen = 0;
    }
}
static inline void pushChar(char ch) {
    if (olen == sizeof(obuf)) flushOut();
    obuf[olen++] = ch;
}
static inline void writeU32(u32 x) {
    char t[12];
    int len = 0;
    do {
        t[len++] = (char)('0' + (int)(x % 10u));
        x /= 10u;
    } while (x);
    while (len) pushChar(t[--len]);
}

int main() {
    u64 nn = 0, kk = 0;
    if (!readU64(nn)) return 0;
    if (!readU64(kk)) kk = 1;
    int n = (int)nn;

    vector<u32> g((size_t)n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        u64 v = 0;
        if (!readU64(v)) v = 0;
        g[i] = (u32)(v % MOD);
    }

    // ---- 线性筛：最小质因子 lp + Omega（带重数质因子个数）----
    vector<int> lp((size_t)n + 1, 0);
    vector<unsigned char> om((size_t)n + 1, 0);
    vector<int> primes;
    primes.reserve(80000);
    for (int i = 2; i <= n; ++i) {
        if (!lp[i]) {
            lp[i] = i;
            om[i] = 1;
            primes.push_back(i);
        }
        for (size_t j = 0; j < primes.size(); ++j) {
            int p = primes[j];
            long long v = (long long)p * (long long)i;
            if (v > (long long)n) break;
            lp[(int)v] = p;
            om[(int)v] = (unsigned char)((int)om[i] + 1);
            if (p == lp[i]) break;
        }
    }

    // ---- 1) g 的狄利克雷逆 ig ----
    vector<u32> acc((size_t)n + 1, 0);
    vector<u32> ig((size_t)n + 1, 0);
    ig[1] = 1u;
    for (int m = 2; m <= n; ++m) acc[m] = g[m];  // 来自 d = 1 的项：ig[1]*g[m]
    for (int d = 2; d <= n; ++d) {
        u32 s = acc[d];
        ig[d] = s ? (MOD - s) : 0u;
        u32 c = ig[d];
        if (c) {
            int q = 2;
            for (int m = d + d; m <= n; m += d, ++q)
                acc[m] = addmod(acc[m], mulmod(c, g[q]));
        }
    }

    // ---- 2) h = Dg * ig，其中 Dg(d) = Omega(d) * g(d)；acc 复用为 h ----
    fill(acc.begin(), acc.end(), 0u);
    for (int d = 2; d <= n; ++d) {
        if (!g[d]) continue;
        u32 c = mulmod((u32)om[d], g[d]);
        if (!c) continue;
        int q = 1;
        for (int m = d; m <= n; m += d, ++q)
            acc[m] = addmod(acc[m], mulmod(c, ig[q]));
    }

    // ---- 3) Du = h * k^{-1}（u = log_* g / k，Du = Omega * u），原地覆盖 acc ----
    u32 invk = powmod((u32)(kk % (u64)MOD), (u64)MOD - 2u);
    for (int m = 1; m <= n; ++m) acc[m] = mulmod(acc[m], invk);

    // ---- 4) f = exp_* u：f(1)=1，f(m) = (Du(m) + S(m)) * Omega(m)^{-1} ----
    u32 invOm[32];
    for (int j = 1; j < 32; ++j) invOm[j] = powmod((u32)j, (u64)MOD - 2u);

    vector<u32> S((size_t)n + 1, 0), f((size_t)n + 1, 0);
    f[1] = 1u;
    for (int m = 2; m <= n; ++m) S[m] = acc[m];  // d = 1 项：f(1) * Du(m)
    for (int d = 2; d <= n; ++d) {
        f[d] = mulmod(S[d], invOm[(int)om[d]]);
        u32 c = f[d];
        if (c) {
            int q = 2;
            for (int m = d + d; m <= n; m += d, ++q)
                S[m] = addmod(S[m], mulmod(c, acc[q]));
        }
    }

    for (int i = 1; i <= n; ++i) {
        writeU32(f[i]);
        pushChar(i == n ? '\n' : ' ');
    }
    flushOut();
    return 0;
}
