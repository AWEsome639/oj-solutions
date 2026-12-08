// UOJ #269 【清华集训2016】如何优雅地求和
// ans = sum_{k=0}^{n} f(k) C(n,k) x^k (1-x)^{n-k}
// f 由点值 a_0..a_m 给出（次数 <= m）。
// 用 Newton 前差：f(k) = sum_j c_j C(k,j), c_j = sum_i (-1)^{j-i} C(j,i) a_i
// 又 sum_k C(k,j) C(n,k) x^k (1-x)^{n-k} = C(n,j) x^j  （整数恒等式）
// => ans = sum_{j=0}^{m} c_j C(n,j) x^j
// c_j 用一次 NTT 卷积求出。模数 998244353 是 NTT 友好模数。
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static long long power_mod(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

static void ntt(vector<int>& a, bool invert) {
    int n = static_cast<int>(a.size());
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) { j ^= bit; bit >>= 1; }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = static_cast<int>(power_mod(PRIMITIVE_ROOT, (MOD - 1) / len));
        if (invert) wlen = static_cast<int>(power_mod(wlen, MOD - 2));
        const int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = static_cast<int>(w * a[i + j + half] % MOD);
                int s = u + v;
                if (s >= MOD) s -= MOD;
                int d = u - v;
                if (d < 0) d += MOD;
                a[i + j] = s;
                a[i + j + half] = d;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        long long inv_n = power_mod(n, MOD - 2);
        for (int i = 0; i < n; ++i) a[i] = static_cast<int>(a[i] * inv_n % MOD);
    }
}

int main() {
    long long n = 0;
    long long x_in = 0;
    int m = 0;
    if (scanf("%lld %d %lld", &n, &m, &x_in) != 3) return 0;
    const int sz = m + 1;
    vector<int> a(sz);
    for (int i = 0; i < sz; ++i) {
        int v = 0;
        if (scanf("%d", &v) != 1) return 0;
        a[i] = v;
    }

    vector<int> fact(sz), inv_fact(sz), inv(sz + 1);
    fact[0] = 1;
    for (int i = 1; i < sz; ++i) fact[i] = static_cast<int>(static_cast<long long>(fact[i - 1]) * i % MOD);
    inv_fact[sz - 1] = static_cast<int>(power_mod(fact[sz - 1], MOD - 2));
    for (int i = sz - 1; i > 0; --i) inv_fact[i - 1] = static_cast<int>(static_cast<long long>(inv_fact[i]) * i % MOD);
    inv[1] = 1;
    for (int i = 2; i <= sz; ++i) {
        inv[i] = static_cast<int>(static_cast<long long>(MOD - MOD / i) * inv[MOD % i] % MOD);
    }

    int need = 1;
    while (need < 2 * sz) need <<= 1;
    vector<int> fa(need, 0), fb(need, 0);
    for (int i = 0; i < sz; ++i) {
        fa[i] = static_cast<int>(static_cast<long long>(a[i]) * inv_fact[i] % MOD);
        int b = inv_fact[i];
        if (i & 1) b = (b == 0) ? 0 : (MOD - b);
        fb[i] = b;
    }
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < need; ++i) fa[i] = static_cast<int>(static_cast<long long>(fa[i]) * fb[i] % MOD);
    ntt(fa, true);

    const long long x = x_in % MOD;
    long long ans = 0;
    long long comb = 1;  // C(n, 0)
    long long xp = 1;    // x^0
    for (int j = 0; j < sz; ++j) {
        long long cj = static_cast<long long>(fa[j]) * fact[j] % MOD;
        ans = (ans + cj * comb % MOD * xp) % MOD;
        long long gap = (n - j) % MOD;
        if (gap < 0) gap += MOD;
        comb = comb * gap % MOD * inv[j + 1] % MOD;
        xp = xp * x % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
