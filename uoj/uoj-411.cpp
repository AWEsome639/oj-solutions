// UOJ #411 【ZJOI2018】树  —  标准 IO（无 .h/grader，含 main）
// 题意：递归随机树（parent(i) ∈ [1,i) 均匀），求独立生成 k 棵 n 点有根树两两同构的概率，模素数 p。
// 答案 = sum_形状 (cnt/N)^k，N=(n-1)!，cnt=n!/(prod sz * |Aut|) => p(C)=n/(prod sz*|Aut|)。
// 记 L[i][x-1] 为「i 棵树、树大小 ≤ x」的欧拉变换背包，h[i]=ln(sum_j (1/j!)^{ik} x^j)。
// 复杂度 O(n^2 log n)；n=2000,k=1e9 实测 0.09s。
#include <cstdio>
#include <vector>

static int P;
static int modpow(long long b, long long e) {
    b %= P; if (b < 0) b += P;
    long long r = 1 % P;
    while (e > 0) { if (e & 1LL) r = r * b % P; b = b * b % P; e >>= 1; }
    return (int)r;
}
static std::vector<int> invp;

// G = ln(F), F[0]=1 ; O(n^2)
static std::vector<int> ser_ln(const std::vector<int>& f) {
    int n = (int)f.size() - 1;
    std::vector<int> g(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long acc = (long long)i * f[i] % P;
        for (int j = 1; j < i; j++)
            acc = (acc - (long long)j * g[j] % P * f[i - j]) % P;
        acc %= P; if (acc < 0) acc += P;
        g[i] = (int)(acc * invp[i] % P);
    }
    return g;
}
// G = exp(F), F[0]=0 ; O(n^2)
static std::vector<int> ser_exp(const std::vector<int>& f) {
    int n = (int)f.size() - 1;
    std::vector<int> g(n + 1, 0);
    g[0] = 1 % P;
    for (int i = 1; i <= n; i++) {
        long long acc = 0;
        for (int j = 1; j <= i; j++)
            acc += (long long)j * f[j] % P * g[i - j] % P;
        acc %= P;
        g[i] = (int)(acc * invp[i] % P);
    }
    return g;
}
int main() {
    int n, k;
    if (scanf("%d %d %d", &n, &k, &P) != 3) return 1;
    std::vector<int> fact(n + 1), invf(n + 1);
    invp.assign(n + 1, 1);
    fact[0] = 1; invf[0] = 1;
    if (n >= 1) { fact[1] = 1 % P; invf[1] = 1 % P; }
    for (int i = 2; i <= n; i++) {
        fact[i] = (int)((long long)fact[i - 1] * i % P);
        invp[i] = (int)((long long)(P - P / i) * invp[P % i] % P);
        invf[i] = (int)((long long)invf[i - 1] * invp[i] % P);
    }
    long long kk = (long long)k % (P - 1);
    // f[x][i] : contribution of i trees of size x
    std::vector<std::vector<int> > f(n + 1), L(n + 1), h(n + 1);
    for (int i = 1; i <= n; i++) {
        f[i].assign(n / i + 1, 0);
        L[i].assign(n / i + 1, 0);
        h[i].assign(n / i + 1, 0);
        L[i][0] = 1 % P;
    }
    for (int i = 1; i <= n; i++) f[1][i] = 1 % P;
    // h[i] = ln( sum_j (1/j!)^{ik} x^j )
    for (int i = 1; i <= n; i++) {
        long long e = (long long)i * kk % (P - 1);
        for (int j = 0; i * j <= n; j++) h[i][j] = modpow(invf[j], e);
        h[i] = ser_ln(h[i]);
    }
    for (int x = 1; x <= n; x++) {
        for (int i = 1; i * x <= n; i++) {
            long long e = ((long long)(P - 1 - i) * kk) % (P - 1);
            f[x][i] = (int)((long long)L[i][x - 1] * modpow(x, e) % P);
        }
        for (int i = 1; i * x <= n; i++) {
            int lim = n / (i * x), lim2 = n / i;
            std::vector<int> tmp(lim + 1, 0);
            for (int p = 1; p <= lim; p++)
                tmp[p] = (int)((long long)h[i][p] * f[x][i * p] % P);
            tmp = ser_exp(tmp);
            std::vector<int> tl(lim2 + 1, 0);
            for (int p = 0; p <= lim; p++)
                for (int j = 0; j <= lim2; j++)
                    if (x * p + j <= lim2)
                        tl[x * p + j] = (int)((tl[x * p + j] + (long long)tmp[p] * L[i][j]) % P);
            L[i] = tl;
        }
    }
    printf("%d\n", (int)((long long)modpow(n, k) * f[n][1] % P));
    return 0;
}
