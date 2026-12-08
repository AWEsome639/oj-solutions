// LibreOJ #6485 「LJJ 学二项式定理」
// 求  S = sum_{i=0}^{n} C(n,i) * s^i * a_{i mod 4}  (mod 998244353)
// 数据: T <= 1e5, n <= 1e18, s,a_r <= 1e8.
//
// 做法: 4 次单位根反演 + 二项式定理, 每询问 4 次快速幂, O(T log p).
//
// ---- 自证 ----
// 记 p = 998244353, w 为 F_p 中的 4 次本原单位根 (w^4 = 1, w^2 = -1 != 1).
//
// 引理(单位根反演): 对整数 i,r,
//     [i == r (mod 4)] = (1/4) * sum_{j=0}^{3} w^{j(i-r)}.
// 证明: i == r 时每项 w^0 = 1, 和 = 4, 右端 = 1.
//       否则 d = i-r 不被 4 整除, 有 w^d != 1 且 w^{4d} = (w^4)^d = 1,
//       故 sum_{j=0}^{3} w^{jd} = (1 - w^{4d}) / (1 - w^{d}) = 0, 右端 = 0.
//       (4 | p-1, 所以 4 在 F_p 中可逆; 上面的等比求和是整数恒等式的模 p 形式.)
//
// 定理: S = (1/4) * sum_{j=0}^{3} ( sum_{r=0}^{3} a_r * w^{-jr} ) * (1 + s*w^j)^n  (mod p).
// 证明: a_{i mod 4} = sum_r a_r [i == r (mod 4)], 代入后有限和可交换:
//     S = (1/4) * sum_{j=0}^{3} sum_{r=0}^{3} a_r w^{-jr} * sum_{i=0}^{n} C(n,i) (s w^j)^i,
//       最后一个内和由二项式定理 = (1 + s w^j)^n (Z 上的恒等式, 模 p 后依然成立).
//
// 常数: w = 3^{(p-1)/4} = 911660635 (实算 w^2 = p-1, w^4 = 1, 阶恰为 4);
//       4^{-1} = 748683265.
// 指数: 对 1 + s w^j != 0 用 Fermat: b^n = b^{n mod (p-1)};
//       1 + s w^j == 0 且 n >= 1 时该项为 0 (不可直接套 Fermat, 单独判);
//       n == 0 时原式 = a_0, 整体特判.
// 溢出: p < 2^30, 单次乘 < 2^60, 全程 long long; 移位只右移 1 位, 不存在 int>>b (b>=32) 的 UB.
// 无任何 clamp.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

constexpr ll MOD  = 998244353LL;  // 素数, MOD = 119 * 2^23 + 1
constexpr ll W    = 911660635LL;  // 4 次本原单位根: W = 3^((MOD-1)/4)
constexpr ll INV4 = 748683265LL;  // 4^{-1} mod MOD

// 0 <= b < MOD, e >= 0
static inline ll powmod(ll b, ll e) {
    b %= MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static char ibuf[1 << 22];
static char obuf[1 << 22];
static size_t ip = 0, il = 0, op = 0;

static inline int gc() {
    if (ip == il) {
        il = fread(ibuf, 1, sizeof(ibuf), stdin);
        ip = 0;
        if (il == 0) return -1;
    }
    return (int)(unsigned char)ibuf[ip++];
}

static inline ll readll() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline void flushOut() {
    if (op) { fwrite(obuf, 1, op, stdout); op = 0; }
}

static inline void writeInt(ll x) {  // x >= 0
    char t[24];
    int k = 0;
    do { t[k++] = (char)('0' + (int)(x % 10)); x /= 10; } while (x > 0);
    while (k > 0) {
        if (op == sizeof(obuf)) flushOut();
        obuf[op++] = t[--k];
    }
}

int main() {
    ll T = readll();
    if (T <= 0) return 0;

    ll pw[4], ipw[4];
    pw[0] = 1;
    for (int j = 1; j < 4; ++j) pw[j] = pw[j - 1] * W % MOD;
    for (int j = 0; j < 4; ++j) ipw[j] = pw[(4 - j) & 3];  // w^{-j}

    const ll PHI = MOD - 1;

    for (ll tc = 0; tc < T; ++tc) {
        ll n = readll(), s = readll();
        ll a0 = readll(), a1 = readll(), a2 = readll(), a3 = readll();

        ll ans;
        if (n == 0) {
            ans = a0 % MOD;                       // C(0,0) * s^0 * a_0
        } else {
            ll e  = n % PHI;
            ll s1 = s % MOD;
            ans = 0;
            for (int j = 0; j < 4; ++j) {
                ll g = (a0 % MOD
                        + a1 % MOD * ipw[j] % MOD
                        + a2 % MOD * ipw[(2 * j) & 3] % MOD
                        + a3 % MOD * ipw[(3 * j) & 3] % MOD) % MOD;
                ll base = (1 + s1 * pw[j]) % MOD;
                ll term = (base == 0) ? 0 : powmod(base, e);
                ans = (ans + g * term) % MOD;
            }
            ans = ans * INV4 % MOD;
        }

        writeInt(ans);
        if (op == sizeof(obuf)) flushOut();
        obuf[op++] = '\n';
    }

    flushOut();
    return 0;
}
