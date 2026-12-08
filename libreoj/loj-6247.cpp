// LOJ #6247 九个太阳
// 题意：给定 n, K（K 是 2 的幂），求 sum_{K | i, 0 <= i <= n} C(n, i) mod 998244353。
//       1 <= n <= 1e15，1 <= K <= 2^20，K 为 2 的幂。
//
// 算法：单位根反演（roots-of-unity filter）。
//   p = 998244353 是素数，p - 1 = 2^23 * 119，3 是模 p 的原根。
//   K = 2^k 且 k <= 20 < 23，故 K | p - 1，域 F_p 中存在本原 K 次单位根
//       omega = 3^((p-1)/K)。
//   对任意整数 j，sum_{i=0}^{K-1} omega^(i*j) 等于 K（当 K | j）或 0（否则），于是
//       sum_{i=0}^{K-1} (1 + omega^i)^n
//         = sum_{j=0}^{n} C(n,j) * sum_{i=0}^{K-1} omega^(i*j)
//         = K * sum_{K | j} C(n,j),
//   即
//       答案 = (1/K) * sum_{i=0}^{K-1} (1 + omega^i)^n  (mod p).
//
// 求和的化简（把快速幂次数减半）：
//   记 A_i = (1 + omega^i)^n。因为 omega^{K-i} = omega^(-i)，有
//       1 + omega^(-i) = omega^(-i) * (1 + omega^i),
//   故 A_{K-i} = A_i * (omega^(-i))^n = A_i * r^i，其中 r = omega^(-n)。
//   于是 i 与 K-i 成对，只需对 i = 1 .. K/2-1 各做一次快速幂：
//       答案 = (1/K) * ( A_0 + sum_{i=1}^{K/2-1} A_i * (1 + r^i) )
//   其中 A_0 = 2^n；i = K/2 那一项是 (1 + (-1))^n = 0^n = 0（循环里 n >= 1）。
//   K = 1 或 2 时这个循环为空，公式退化为 2^n / K，仍成立。
//
// 复杂度 O(K log n) 时间、O(1) 额外空间；实测最坏点（n 取 1e15 内 popcount 最大的
// 985162418487295，K = 2^20）约 0.08 s。
//
// 关于取模：
//   * p 固定为 998244353，已用 Miller-Rabin 确认是素数，p - 1 = 2^23 * 119，3 是原根；
//     本做法只用到「2^23 | p - 1」（保证本原 K 次单位根存在）和「p 为奇数」。
//   * 除以 K = 2^k 用「连续乘 (p+1)/2（即 2 的逆）k 次」实现，只依赖 p 为奇数，
//     没有使用通用模逆（不依赖扩展欧几里得）。
//   * 所有乘法都在 64 位无符号整数里做 a*b % MOD：a, b < p < 2^30，乘积 < 2^60 不溢出。
//
// 题目保证 K 是 2 的幂且 1 <= K <= 2^20；若 K 不是 2 的幂，本做法不适用（无需处理）。

#include <cstdio>

typedef unsigned long long u64;
typedef unsigned int u32;

static const u32 MOD = 998244353u;

// a, b < MOD < 2^30，乘积 < 2^60，用 64 位无符号整数承载再取模，不会溢出。
static inline u32 mulmod(u32 a, u32 b) {
    return (u32)(((u64)a * (u64)b) % (u64)MOD);
}

// 模幂：底数 a < MOD，指数 e 为 64 位无符号整数（这里 e <= 1e15），逐位右移安全。
static u32 powmod(u32 a, u64 e) {
    u32 r = 1u;
    while (e > 0) {
        if (e & 1u) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

int main() {
    u64 n = 0;
    u32 K = 1;
    if (std::scanf("%llu %u", &n, &K) != 2) return 0;

    // K > n 时只有 i = 0 满足 K | i，答案为 C(n,0) = 1（n = 0 也走这一支）。
    if ((u64)K > n) {
        std::puts("1");
        return 0;
    }

    // k = log2(K)；K <= 2^20，左移量 < 32，安全。
    u32 k = 0;
    while (((u32)1u << k) < K) ++k;

    // omega = 3^((p-1)/K)，是 K 次本原单位根。(p-1)/K = 119 * 2^(23-k)。
    const u32 omega = powmod(3u, (u64)119u * ((u64)1u << (23u - k)));

    // r = omega^(-n)：为了把 i 与 K-i 配对。
    const u32 omegaInv = powmod(omega, (u64)K - 1u);  // omega^(-1) = omega^(K-1)
    const u32 r = powmod(omegaInv, n);

    u32 sum = powmod(2u, n);  // i = 0 的项 A_0 = (1 + omega^0)^n = 2^n

    u32 w = omega;  // omega^i，从 i = 1 开始
    u32 ri = r;     // r^i，从 i = 1 开始
    for (u32 i = 1; i < (K >> 1); ++i) {
        // i 在 [1, K/2) 内，omega^i != -1，所以 1 + omega^i 不为 0；仍规约一次以防万一。
        const u32 a = powmod((1u + w) % MOD, n);  // A_i
        const u32 b = mulmod(a, ri);              // A_{K-i}
        sum += a;
        if (sum >= MOD) sum -= MOD;
        sum += b;
        if (sum >= MOD) sum -= MOD;
        w = mulmod(w, omega);
        ri = mulmod(ri, r);
    }

    // 除以 K = 2^k：乘 2^{-1} 共 k 次，2^{-1} = (p+1)/2，只要求 p 是奇数。
    const u32 inv2 = (MOD + 1u) / 2u;
    u32 invK = 1u;
    for (u32 t = 0; t < k; ++t) invK = mulmod(invK, inv2);

    std::printf("%u\n", mulmod(sum, invK));
    return 0;
}
