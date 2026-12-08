// UOJ #796 【NOI 春季测试 2023】幂次
// 统计 [1,n] 中能写成 a^b (b>=k) 的正整数个数。 n<=1e18, k<=100。
//
// 路线：设 e(x) 为 x 的最大指数（x = g^{e(x)}, g 非完全幂）。x 可写成 a^b
// 当且仅当 b | e(x)（x>=2）。故"存在 b>=k" <=> e(x) >= k。
// 令 A_d = { [2,n] 中 d 次幂 }，|A_d| = floor(n^{1/d}) - 1，且 |A_d| = sum_{e: d|e} f(e)
// （f(e) = 最大指数恰为 e 的个数）。反演得 f(e) = sum_{d: e|d} mu(d/e)|A_d|。
// 答案 = 1 + sum_{e>=k} f(e) = 1 + sum_{d>=k} |A_d| * (sum_{e|d, e>=k} mu(d/e))。
// 2^59 <= 1e18 < 2^60，故 d 只需到 59（更大时 |A_d| = 0 自动跳过）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>

typedef unsigned long long ull;
typedef long long ll;

static const int LIM = 62;   // 指数上界（2^59 <= 1e18 < 2^60）

// ---------- 快速输入 ----------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static bool readUll(ull &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    ull v = 0;
    while (c >= '0' && c <= '9') { v = v * 10ULL + (ull)(c - '0'); c = gc(); }
    out = v;
    return true;
}

// ---------- 幂比较：a^e <= n ? ----------
// 用 __int128 累乘，一旦超 n 立刻返回，避免溢出。
static inline bool powLeq(ull a, int e, ull n) {
    __int128 acc = 1;
    for (int i = 0; i < e; ++i) {
        acc *= (__int128)a;
        if (acc > (__int128)n) return false;
    }
    return true;
}

// floor(n^{1/e})，精确整数版：long double 估初值，再用 powLeq 双向夹逼修正。
static ull iroot(ull n, int e) {
    if (e == 1) return n;
    if (n == 0) return 0;
    ull r;
    if (e == 2) {
        r = (ull)sqrtl((long double)n);
    } else {
        long double v = powl((long double)n, 1.0L / (long double)e);
        r = (v < 1.0L) ? 1ULL : (ull)v;
        if (r < 1) r = 1;
    }
    if (r == 0) r = 1;
    // 上修（long double 可能低估）
    while (r < n && powLeq(r + 1, e, n)) ++r;
    // 下修（long double 可能高估）
    while (r > 1 && !powLeq(r, e, n)) --r;
    // 满规模不变式：r 必须是精确的 floor(n^{1/e})
    assert(r >= 1);
    assert(powLeq(r, e, n));
    assert(r == n || !powLeq(r + 1, e, n));
    return r;
}

// ---------- Möbius（只需到 LIM） ----------
static int mu[LIM + 1];
static void initMu() {
    memset(mu, 0, sizeof(mu));
    mu[1] = 1;
    for (int i = 1; i <= LIM; ++i) {
        if (!mu[i]) continue;
        for (int j = i + i; j <= LIM; j += i) mu[j] -= mu[i];
    }
}

int main() {
    ull n = 0, kk = 0;
    if (!readUll(n)) return 0;
    if (!readUll(kk)) return 0;
    ll k = (ll)kk;

    // 超出题目保证的范围 -> 直接 abort，不做静默截断
    if (n < 1 || n > 1000000000000000000ULL) abort();
    if (k < 1 || k > 100) abort();

    if (k == 1) {                       // 每个 x = x^1
        printf("%llu\n", n);
        return 0;
    }

    initMu();

    // ans = 1 （只算 x = 1）+ sum_{d>=k} |A_d| * S_d,  S_d = sum_{e|d, e>=k} mu(d/e)
    ll ans = 1;
    for (int d = (int)k; d <= LIM; ++d) {
        if (iroot(n, d) < 2) break;     // |A_d| = 0，且随 d 单调，后面全为 0
        ll S = 0;
        for (int e = (int)k; e <= d; ++e)
            if (d % e == 0) S += mu[d / e];
        if (S == 0) continue;
        ans += (ll)(iroot(n, d) - 1) * S;
    }

    assert(ans >= 1);
    printf("%lld\n", ans);
    return 0;
}
