// loj-2038 「SHOI2015」超能粒子炮・改
// 题意：T 组询问，求 sum_{i=0}^{k} C(n,i) mod 2333，n,k <= 1e18。
// 做法：2333 是质数，用 Lucas 定理按 2333 进制拆位。
//   记 F(n,k) = sum_{i=0}^{k} C(n,i) mod p（k<0 时为 0，k>=n 时为 2^n）。
//   令 n = n1*p + n0, k = k1*p + k0，则
//     sum_{i=0}^{k} C(n,i)
//   = sum_{i1=0}^{k1-1} C(n1,i1) * sum_{i0=0}^{p-1} C(n0,i0)
//     + C(n1,k1) * sum_{i0=0}^{k0} C(n0,i0)
//   = F(n1,k1-1) * 2^{n0} + C(n1,k1) * prefix[n0][k0]  (mod p)。
//   递归深度 O(log_p n) <= 6；C(n1,k1) 继续 Lucas 递归。
//   预处理 p x p 的杨辉三角及每行前缀和（uint16 足够，约 22MB）。
#include <cstdio>
#include <cstring>
#include <cstdint>
using namespace std;

static const int P = 2333;
static const int MAXP = 2333;

static uint16_t C[MAXP + 1][MAXP + 1];
static uint16_t PRE[MAXP + 1][MAXP + 1];
static int POW2[MAXP + 1];

// 快速幂 2^e mod P（e 最大 1e18）
static long long pow2mod(unsigned long long e) {
    long long r = 1, b = 2;
    while (e) {
        if (e & 1) r = r * b % P;
        b = b * b % P;
        e >>= 1;
    }
    return r;
}

// C(n,k) mod P by Lucas
static long long lucas(unsigned long long n, unsigned long long k) {
    if (k > n) return 0;
    long long res = 1;
    while (n > 0 || k > 0) {
        int ni = (int)(n % P), ki = (int)(k % P);
        res = res * C[ni][ki] % P;
        n /= P;
        k /= P;
    }
    return res;
}

// F(n,k) = sum_{i=0}^{k} C(n,i) mod P
static long long F(unsigned long long n, long long k) {
    if (k < 0) return 0;
    if (n == 0) return 1;
    if ((unsigned long long)k >= n) return pow2mod(n);
    int n0 = (int)(n % P);
    unsigned long long n1 = n / P;
    unsigned long long k1 = (unsigned long long)k / P;
    int k0 = (int)(k % P);
    long long left = F(n1, (long long)k1 - 1) * POW2[n0] % P;
    long long c = lucas(n1, k1);
    long long right = c * PRE[n0][k0] % P;
    return (left + right) % P;
}

int main() {
    // 杨辉三角 + 行前缀和
    for (int i = 0; i <= MAXP; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) {
            int v = C[i - 1][j - 1] + C[i - 1][j];
            if (v >= P) v -= P;
            C[i][j] = (uint16_t)v;
        }
        int s = 0;
        for (int j = 0; j <= MAXP; j++) {
            s += C[i][j];
            if (s >= P) s -= P;
            PRE[i][j] = (uint16_t)s;
        }
    }
    POW2[0] = 1;
    for (int i = 1; i <= MAXP; i++) POW2[i] = POW2[i - 1] * 2 % P;

    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        unsigned long long n, k;
        scanf("%llu %llu", &n, &k);
        printf("%lld\n", F(n, (long long)k));
    }
    return 0;
}
