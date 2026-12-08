// UOJ #34 多项式乘法
// 题面: 0 <= n,m <= 1e5, 系数 0..9, 无模数 => 要求精确整数卷积
// 做法: NTT + 双模数 CRT（精确）
//   单模 998244353 时系数上界 (min(n,m)+1)*9*9 ≈ 8.1e6 < 模数, 其实单模就精确;
//   这里仍用两个 NTT 友好素数 (998244353, 1004535809) 做 CRT, 上界 ~1e18, 更稳
// 复杂度 O(L log L), L = 2^ceil(log2(n+m+1)) <= 2^18
#include <cstdio>
#include <cstring>
#include <vector>

typedef long long ll;

static const int P1 = 998244353;      // 119 * 2^23 + 1
static const int P2 = 1004535809;     // 479 * 2^21 + 1
static const int G = 3;

typedef unsigned long long u64;
static ll modpow(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) r = (ll)((u64)r * (u64)a % (u64)m);
        a = (ll)((u64)a * (u64)a % (u64)m);
        e >>= 1;
    }
    return r;
}

// 原地 NTT; invert=true 时做逆变换。按级预计算旋转因子，乘法全用 u64（<2^63 不溢出）
static void ntt(std::vector<int> &a, bool invert, int mod) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {          // 位反转置换
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    static std::vector<int> ws;
    for (int len = 2; len <= n; len <<= 1) {
        const int half = len >> 1;
        u64 wlen = (u64)modpow(G, (mod - 1) / len, mod);
        if (invert) wlen = (u64)modpow((ll)wlen, mod - 2, mod);
        ws.assign((size_t)half, 1);
        for (int j = 1; j < half; ++j) ws[(size_t)j] = (int)((u64)ws[(size_t)j - 1] * wlen % (u64)mod);
        for (int i = 0; i < n; i += len) {
            int *p = a.data() + i;
            for (int j = 0; j < half; ++j) {
                int u = p[j];
                int v = (int)((u64)p[j + half] * (u64)ws[(size_t)j] % (u64)mod);
                int x = u + v; if (x >= mod) x -= mod;
                int y = u - v; if (y < 0) y += mod;
                p[j] = x;
                p[j + half] = y;
            }
        }
    }
    if (invert) {
        ll inv_n = modpow(n, mod - 2, mod);
        for (int i = 0; i < n; ++i) a[i] = (int)((u64)a[i] * (u64)inv_n % (u64)mod);
    }
}

static std::vector<int> convolve_mod(const std::vector<int> &A, const std::vector<int> &B, int mod) {
    int need = (int)A.size() + (int)B.size() - 1;
    int L = 1;
    while (L < need) L <<= 1;
    std::vector<int> fa((size_t)L, 0), fb((size_t)L, 0);
    for (size_t i = 0; i < A.size(); ++i) fa[i] = A[i] % mod;
    for (size_t i = 0; i < B.size(); ++i) fb[i] = B[i] % mod;
    ntt(fa, false, mod);
    ntt(fb, false, mod);
    for (int i = 0; i < L; ++i) fa[i] = (int)((ll)fa[i] * fb[i] % mod);
    ntt(fa, true, mod);
    fa.resize((size_t)need);
    return fa;
}

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n < 0) n = 0;
    if (m < 0) m = 0;
    std::vector<int> A((size_t)n + 1), B((size_t)m + 1);
    for (int i = 0; i <= n; ++i) if (scanf("%d", &A[i]) != 1) A[i] = 0;
    for (int i = 0; i <= m; ++i) if (scanf("%d", &B[i]) != 1) B[i] = 0;

    // 结果系数的严格上界: maxCoef^2 * (min(n,m)+1)
    ll maxA = 0, maxB = 0;
    for (size_t i = 0; i < A.size(); ++i) if (A[i] > maxA) maxA = A[i];
    for (size_t i = 0; i < B.size(); ++i) if (B[i] > maxB) maxB = B[i];
    int terms = (n < m ? n : m) + 1;
    ll bound = maxA * maxB * (ll)terms;          // 最大可能的输出系数

    std::vector<ll> res;
    if (bound < P1) {
        // 上界小于模数 => 单模即精确（题面保证系数<=9, 上界 8.1e6 << P1）
        std::vector<int> r1 = convolve_mod(A, B, P1);
        res.assign(r1.begin(), r1.end());
    } else {
        std::vector<int> r1 = convolve_mod(A, B, P1);
        std::vector<int> r2 = convolve_mod(A, B, P2);
        ll invP1 = modpow(P1 % P2, P2 - 2, P2);
        res.assign(r1.size(), 0);
        for (size_t i = 0; i < r1.size(); ++i) {
            ll t = (r2[i] - (ll)r1[i]) % P2;
            if (t < 0) t += P2;
            t = (ll)((__int128)t * invP1 % P2);
            res[i] = (ll)r1[i] + (ll)P1 * t;
        }
    }
    size_t need = res.size();

    std::vector<char> out;
    out.reserve(need * 12 + 8);
    for (size_t i = 0; i < need; ++i) {
        ll v = res[i];
        char tmp[24]; int tl = 0;
        if (v == 0) tmp[tl++] = '0';
        while (v > 0) { tmp[tl++] = (char)('0' + (int)(v % 10)); v /= 10; }
        while (tl > 0) out.push_back(tmp[--tl]);
        out.push_back(i + 1 == need ? '\n' : ' ');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
