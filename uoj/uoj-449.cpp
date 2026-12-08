// UOJ #449 【集训队作业2018】喂鸽子
// E[T] = sum_{t>=0} P(T > t)
//      = sum_{m=1..n} (-1)^{m+1} C(n,m) * (n/m) * S_m
//   S_m = sum_{c>=0} h_m(c)/m^c ,  h_m(c) = 长度 c、m 元、每元出现 <= k-1 次的串数
//   h_m(c) = c! [x^c] P(x)^m ,  P(x) = sum_{j=0}^{k-1} x^j / j!
// 模 998244353，P^m 用 NTT 逐次卷积（次数 <= n(k-1) <= 49950 < 2^16）。
#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long i64;
static const int MOD = 998244353;
static const int ROOT = 3;

static int power(int a, long long e) {
    i64 r = 1, b = a % MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

static void ntt(std::vector<int> &a, bool inverse) {
    int n = (int)a.size();
    if (n <= 1) return;
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = power(ROOT, (MOD - 1) / len);
        if (inverse) w = power(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            i64 cur = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(cur * a[i + j + half] % MOD);
                int s = u + v;
                a[i + j] = (s >= MOD) ? s - MOD : s;
                int d = u - v;
                a[i + j + half] = (d < 0) ? d + MOD : d;
                cur = cur * w % MOD;
            }
        }
    }
    if (inverse) {
        int ninv = power(n, MOD - 2);
        for (int i = 0; i < n; ++i) a[i] = (int)((i64)a[i] * ninv % MOD);
    }
}

int main() {
    int n = 0, k = 0;
    if (scanf("%d %d", &n, &k) != 2) return 0;

    int maxC = n * (k - 1);                 // 需要的最高次数
    int maxF = std::max(maxC, n);           // 阶乘要覆盖 maxC 与 n
    std::vector<int> fact(maxF + 1), invfact(maxF + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxF; ++i) fact[i] = (int)((i64)fact[i - 1] * i % MOD);
    invfact[maxF] = power(fact[maxF], MOD - 2);
    for (int i = maxF; i >= 1; --i) invfact[i - 1] = (int)((i64)invfact[i] * i % MOD);

    // C(n,m)
    std::vector<int> cnk(n + 1, 0);
    for (int m = 0; m <= n; ++m) {
        i64 v = 1;
        for (int i = 0; i < m; ++i) v = v * (n - i) % MOD;
        cnk[m] = (int)(v * invfact[m] % MOD);
    }

    int sz = 1;
    while (sz <= maxC) sz <<= 1;            // sz > maxC，保证线性卷积不回绕

    std::vector<int> phat(sz, 0);           // P(x) = sum_{j<k} x^j / j!
    for (int j = 0; j < k; ++j) phat[j] = invfact[j];
    ntt(phat, false);

    std::vector<int> cur(sz, 0), tmp(sz, 0);
    cur[0] = 1;                             // cur = P^{m-1}

    i64 ans = 0;
    for (int m = 1; m <= n; ++m) {
        tmp = cur;
        ntt(tmp, false);
        for (int i = 0; i < sz; ++i) tmp[i] = (int)((i64)tmp[i] * phat[i] % MOD);
        ntt(tmp, true);                     // tmp 现在是 P^m 的系数

        int lim = std::min(m * (k - 1), maxC);
        int invm = power(m, MOD - 2);
        i64 s = 0, pw = 1;
        for (int c = 0; c <= lim; ++c) {
            s = (s + (i64)tmp[c] * fact[c] % MOD * pw) % MOD;
            pw = pw * invm % MOD;
        }
        i64 term = s * cnk[m] % MOD * n % MOD * invm % MOD;
        if (m & 1) ans = (ans + term) % MOD;
        else ans = (ans - term % MOD + MOD) % MOD;

        cur = tmp;                          // 下一轮的 P^{m}
    }
    printf("%lld\n", (ans % MOD + MOD) % MOD);
    return 0;
}
