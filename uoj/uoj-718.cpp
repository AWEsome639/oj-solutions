// UOJ #718 【北大集训2021】算术
//
// 结论：一次“每 k 位分段 + 奇段取负”的映射把输入 N 变成输出 M 后，对任意数字都保持
//   “N ≡ 0 (mod p) ⟺ M ≡ 0 (mod p)”，当且仅当 b^(k+1) ≡ -1 (mod p)（即 k+1 是 b 模 p 的半阶）。
// 推导：第 i 段在 N 中系数 b^(ki)，在 M 中系数 (-1)^i b^(n-i)；两线性型核相同 ⇒ 系数成比例，
//   i=0 给出比例 u=b^(-n)，代回第 i 项得 b^(ki)·b^(n-i)·(-1)^i = const ⇔ b^(k+1) ≡ -1。
//   必要性用 2 段即可（b^k > p 使各段值覆盖全体剩余），充分性由 b^k = -b^(-1) 直接得到。
// 于是只需 b 模 p 的阶 d：
//   d 为奇数 ⇒ -1 ∉ <b> ⇒ -1；d 偶且 b^(d/2) ≢ -1 ⇒ -1；d=2 ⇒ 最小 j=k+1≥2 为 j=3 ⇒ k=2；
//   d≥4 ⇒ 最小 j=d/2 ⇒ k=d/2-1。  p=2 特判：-1≡1，b 奇 ⇒ k=1，b 偶 ⇒ -1。
// 复杂度：一次 Pollard-Rho 分解 p 与 φ(p)（O(p^(1/4)) 级），每组询问 O(Ω(φ(p)) log p) 次模乘。
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <algorithm>

typedef unsigned long long u64;
typedef __uint128_t u128;

static const size_t BUFSZ = 1u << 23;          // 8 MiB；最坏输入 T=1e5、b≤1e16 约 1.9 MB
static char g_in[BUFSZ];
static char g_out[1u << 22];

// ------------------------- 模乘：p < 2^50 -------------------------
// 商 a*b/p ≤ p < 2^50，双精度相对误差 2^-52 ⇒ 商误差 < 0.25；a*b - q*p 按 2^64 回绕后
// 恰为真值（真值 ∈ (-p, 2p) 可用 i64 表示），故一次修正确保结果落在 [0,p)。
static inline u64 mulmod(u64 a, u64 b, u64 p) {
    u64 q = (u64)((double)a * (double)b / (double)p);
    long long c = (long long)(a * b - q * p);
    if (c < 0) c += (long long)p;
    else if (c >= (long long)p) c -= (long long)p;
    return (u64)c;
}

static u64 powmod(u64 a, u64 e, u64 p) {
    u64 r = 1 % p;
    a %= p;
    while (e) {
        if (e & 1) r = mulmod(r, a, p);
        a = mulmod(a, a, p);
        e >>= 1;
    }
    return r;
}

static inline u64 gcd64(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }

// ------------------------- Miller-Rabin（n < 2^64，本程序 n ≤ 1e15） -------------------------
static const u64 SMALLP[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

static bool isPrime(u64 n) {
    if (n < 2) return false;
    for (int i = 0; i < 12; ++i) if (n % SMALLP[i] == 0) return n == SMALLP[i];
    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        u64 x = powmod(SMALLP[i] % n, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int j = 1; j < s; ++j) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

// ------------------------- Pollard-Rho -------------------------
static u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    for (u64 c = 1; ; ++c) {
        u64 x = 2, y = 2, d = 1;
        while (d == 1) {
            x = (u64)(((u128)mulmod(x, x, n) + c) % n);
            y = (u64)(((u128)mulmod(y, y, n) + c) % n);
            y = (u64)(((u128)mulmod(y, y, n) + c) % n);
            u64 dif = x > y ? x - y : y - x;
            d = gcd64(dif, n);
        }
        if (d != n) return d;
    }
}

static void factorRec(u64 n, std::vector<u64>& out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    u64 d = pollard(n);
    factorRec(d, out);
    factorRec(n / d, out);
}

int main() {
    size_t got = fread(g_in, 1, BUFSZ, stdin);
    assert(got < BUFSZ);                       // 缓冲区必须严格大于最坏输入
    g_in[got] = 0;
    size_t pos = 0;
    auto nextInt = [&]() -> u64 {
        while (pos < got && (g_in[pos] < '0' || g_in[pos] > '9')) ++pos;
        u64 v = 0;
        while (pos < got && g_in[pos] >= '0' && g_in[pos] <= '9') v = v * 10 + (u64)(g_in[pos++] - '0');
        return v;
    };
    size_t opos = 0;
    auto putInt = [&](bool neg, u64 v) {
        char tmp[24];
        int n = 0;
        if (v == 0) tmp[n++] = '0';
        while (v) { tmp[n++] = (char)('0' + (int)(v % 10)); v /= 10; }
        if (neg) tmp[n++] = '-';
        while (n) g_out[opos++] = tmp[--n];
        g_out[opos++] = '\n';
    };

    u64 T = nextInt(), p = nextInt();
    assert(p >= 2 && p <= 1000000000000000ull);
    assert(T >= 1 && T <= 100000);

    if (p == 2) {                              // 特判：-1 ≡ 1 (mod 2)
        for (u64 i = 0; i < T; ++i) {
            u64 b = nextInt();
            putInt(b % 2 == 0, 1);
        }
        fwrite(g_out, 1, opos, stdout);
        return 0;
    }

    // 分解 p，算 φ(p)
    std::vector<u64> pf;
    factorRec(p, pf);
    std::sort(pf.begin(), pf.end());
    u128 phi128 = 1;
    for (size_t i = 0; i < pf.size();) {
        size_t j = i;
        while (j < pf.size() && pf[j] == pf[i]) ++j;
        u64 q = pf[i], e = (u64)(j - i);
        u128 term = (u128)(q - 1);
        for (u64 t = 0; t + 1 < e; ++t) term *= q;
        phi128 *= term;
        i = j;
    }
    assert(phi128 <= (u128)1000000000000000ull);
    u64 phi = (u64)phi128;

    // 分解 φ(p)，取互异素因子
    std::vector<u64> ff;
    factorRec(phi, ff);
    std::sort(ff.begin(), ff.end());
    std::vector<u64> dist;
    for (size_t i = 0; i < ff.size(); ++i)
        if (i == 0 || ff[i] != ff[i - 1]) dist.push_back(ff[i]);

    for (u64 qi = 0; qi < T; ++qi) {
        u64 b = nextInt();
        b %= p;
        if (gcd64(b, p) != 1) { putInt(true, 1); continue; }
        u64 d = phi;
        for (size_t i = 0; i < dist.size(); ++i) {
            u64 l = dist[i];
            while (d % l == 0 && powmod(b, d / l, p) == 1) d /= l;
        }
        if ((d & 1) || powmod(b, d / 2, p) != p - 1) { putInt(true, 1); continue; }
        putInt(false, d == 2 ? 2 : d / 2 - 1);
    }
    fwrite(g_out, 1, opos, stdout);
    return 0;
}
