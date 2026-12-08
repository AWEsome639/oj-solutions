// LOJ 10220 「一本通 6.5 例 2」Fibonacci 第 n 项
// 矩阵快速幂: [f(k+1), f(k)]^T = [[1,1],[1,0]]^k * [1,0]^T
#include <cstdio>

typedef unsigned long long ull;

static ull MOD;

struct Mat {
    ull a[2][2];
};

static Mat mul(const Mat &x, const Mat &y) {
    Mat r;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) {
            // 每项 < MOD <= 1e9+10, 乘积 < 1.1e18, 两项和 < 2.2e18 < 2^64
            unsigned __int128 s = 0;
            for (int t = 0; t < 2; ++t) s += (unsigned __int128)x.a[i][t] * y.a[t][j];
            r.a[i][j] = (ull)(s % MOD);
        }
    return r;
}

int main() {
    ull n;
    if (scanf("%llu %llu", &n, &MOD) != 2) return 0;
    // f1 = 1, f2 = 1, fn = f(n-1)+f(n-2); 目标 f_n
    // [f(n), f(n-1)]^T = M^(n-1) * [f(1), f(0)]^T, f(0)=0
    Mat base;
    base.a[0][0] = 1 % MOD; base.a[0][1] = 1 % MOD;
    base.a[1][0] = 1 % MOD; base.a[1][1] = 0;
    Mat res; // 单位阵
    res.a[0][0] = 1 % MOD; res.a[0][1] = 0;
    res.a[1][0] = 0; res.a[1][1] = 1 % MOD;
    ull e = n - 1;
    while (e) {
        if (e & 1ULL) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    // [f(n), f(n-1)] = res * [1, 0]
    printf("%llu\n", (ull)(res.a[0][0] % MOD));
    return 0;
}
