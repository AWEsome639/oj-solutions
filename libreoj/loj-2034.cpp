// LOJ-2034 「SDOI2016」排列计数
// 题意：T 组询问，求 1..n 的排列中恰有 m 个位置满足 A_i = i 的个数，mod 1e9+7。
// n,m ≤ 1e6, T ≤ 5e5。
// 做法：ans = C(n,m) * D(n-m)，D 为错排数。预处理阶乘/逆元/错排。
#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

static const long long MOD = 1000000007LL;

static long long pw(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qn((size_t)T), qm((size_t)T);
    int mx = 0;
    for (int i = 0; i < T; i++) {
        if (scanf("%d %d", &qn[i], &qm[i]) != 2) { T = i; break; }
        if (qn[i] > mx) mx = qn[i];
    }

    int N = mx + 2;
    vector<long long> fact((size_t)N), invf((size_t)N), D((size_t)N);
    if (N > 0) fact[0] = 1;
    for (int i = 1; i < N; i++) fact[i] = fact[i - 1] * i % MOD;
    invf[N - 1] = pw(fact[N - 1], MOD - 2);
    for (int i = N - 2; i >= 0; i--) invf[i] = invf[i + 1] * (i + 1) % MOD;

    D[0] = 1;                                  // 空排列 1 种
    if (N > 1) D[1] = 0;                       // 1 个元素无错排
    for (int i = 2; i < N; i++) D[i] = (long long)(i - 1) % MOD * ((D[i - 1] + D[i - 2]) % MOD) % MOD;

    vector<char> out;
    out.reserve((size_t)T * 12);
    char buf[24];
    for (int i = 0; i < T; i++) {
        int n = qn[i], m = qm[i];
        long long ans = 0;
        if (m <= n) {
            long long c = fact[n] * invf[m] % MOD * invf[n - m] % MOD;
            ans = c * D[n - m] % MOD;
        }
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        for (int j = 0; j < len; j++) out.push_back(buf[j]);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
