// LibreOJ #10234 「一本通 6.6 练习 5」Combination
// 原题：BZOJ 2982
// 求 C(n,m) mod 10007，t 组询问，1<=t<=200，1<=m<=n<=2e8，模数 p=10007 为质数。
//
// ── 推导：为什么可以直接用 Lucas 定理 ─────────────────────────────
// 1) 组合数 C(n,m) = n!/(m!(n-m)!)；当 n>=p 时 n! 含因子 p，n! mod p = 0，
//    阶乘逆元直接算会得到 0/0，必须换路子。
// 2) 在模质数 p 下，二项式系数满足 C(p,i) ≡ 0 (mod p)（0<i<p），因为
//    p!/(i!(p-i)!) 的分子含因子 p，分母两项都 <p 不含 p，约不掉。
//    于是 (1+x)^p ≡ 1 + x^p (mod p)。
// 3) 把 n,m 写成 p 进制：n = Σ n_i p^i，m = Σ m_i p^i（0<=n_i,m_i<p）：
//       (1+x)^n = Π_i ((1+x)^{p^i})^{n_i} ≡ Π_i (1+x^{p^i})^{n_i} (mod p).
//    第 i 个因子只出现次数为 p^i 倍数的项，而 p 进制表示唯一，
//    所以 x^m 的系数只能由“每一位各取一项”相乘得到，即
//       C(n,m) ≡ Π_i C(n_i,m_i) (mod p)                —— Lucas 定理。
//    某位 m_i > n_i 时该位 C(n_i,m_i)=0，整体即为 0。
// 4) 每一位 0<=n_i,m_i<p，C(n_i,m_i) 用 0!..(p-1)! 预处理 + 费马小定理
//    （a^{p-1}≡1 ⇒ a^{-1}≡a^{p-2}，a 非 0）求逆元，O(p) 建表、O(1) 查。
//
// 复杂度：预处理 O(p)，每组 O(log_p n)（p=10007 时位数 <=2），总 O(p + t log_p n)。
// 注意：p=10007 时 n 最大 2e8，p 进制只有 2 位；全程只用 int 乘法（<10007^2≈1e8，安全）。

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 10007;

static int fact[MOD];    // fact[i] = i! mod p
static int invfact[MOD]; // invfact[i] = (i!)^{-1} mod p

// 快速幂：a^e mod MOD，e>=0
static int power_mod(int a, int e) {
    int r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = (int)((long long)r * a % MOD);
        a = (int)((long long)a * a % MOD);
        e >>= 1;
    }
    return r;
}

// 预处理 0!..(MOD-1)! 及其逆元。MOD 为质数，所以 (MOD-1)! ≢ 0，可整体求逆。
static void init() {
    fact[0] = 1 % MOD;
    for (int i = 1; i < MOD; ++i)
        fact[i] = (int)((long long)fact[i - 1] * i % MOD);
    invfact[MOD - 1] = power_mod(fact[MOD - 1], MOD - 2); // 费马小定理
    for (int i = MOD - 1; i >= 1; --i)
        invfact[i - 1] = (int)((long long)invfact[i] * i % MOD);
}

// 0 <= a,b < MOD 时的 C(a,b) mod MOD
static int comb_small(int a, int b) {
    if (b < 0 || b > a) return 0;
    return (int)((long long)fact[a] * invfact[b] % MOD * invfact[a - b] % MOD);
}

// Lucas：C(n,m) mod MOD = Π C(n_i, m_i)
static int lucas(int n, int m) {
    int res = 1 % MOD;
    while (n > 0 || m > 0) {
        int ni = n % MOD;
        int mi = m % MOD;
        if (mi > ni) return 0;          // 该位无解 ⇒ 整体 0
        res = (int)((long long)res * comb_small(ni, mi) % MOD);
        n /= MOD;
        m /= MOD;
    }
    return res;
}

// ── 快速读入（t<=200，但用 fread 缓冲更稳，避免 scanf 在大量数据时慢） ──
namespace io {
    static char buf[1 << 16];
    static int len = 0, pos = 0;
    inline int readChar() {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        return buf[pos++];
    }
    inline bool readInt(int &out) {
        int c = readChar();
        while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
        if (c == -1) return false;
        int sign = 1;
        if (c == '-') { sign = -1; c = readChar(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
        out = x * sign;
        return true;
    }
}

int main() {
    init();
    int t;
    if (!io::readInt(t)) return 0;
    for (int i = 0; i < t; ++i) {
        int n, m;
        if (!io::readInt(n)) return 0;
        if (!io::readInt(m)) return 0;
        printf("%d\n", lucas(n, m));
    }
    return 0;
}
