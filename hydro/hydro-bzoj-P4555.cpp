// BZOJ P4555 [TJOI2016 & HEOI2016] Sum
// f(n) = sum_{i=0..n} sum_{j=0..i} S(i,j) * 2^j * j!  (mod 998244353)
//
// Use the explicit formula of the Stirling numbers of the second kind:
//   S(i,j) = 1/j! * sum_{k=0..j} (-1)^k * C(j,k) * (j-k)^i
// Then
//   f(n) = sum_{j=0..n} 2^j * j! * sum_{k=0..j} (-1)^k/k! *
//          ( sum_{i=0..n} (j-k)^i ) / (j-k)!
// which is a convolution of
//   a[k] = (-1)^k / k!
//   b[m] = ( sum_{i=0..n} m^i ) / m!
// Compute b[m] by the geometric series (m >= 2), and handle m = 0, 1 directly.
// Then NTT convolution, answer = sum_j 2^j * j! * conv[j].

#include <cstdio>
#include <algorithm>
using namespace std;

static const int MOD = 998244353;
static const int ROOT = 3;
static const int MAXN = 100005;
static const int MAXLEN = 1 << 18;  // 262144 >= 2 * 100000 + 1

int fac[MAXN];
int ifac[MAXN];
int invn[MAXN];
int A[MAXLEN];
int B[MAXLEN];

long long power_mod(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1LL) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void ntt(int *a, int n, bool invert) {
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = (int)power_mod(ROOT, (MOD - 1) / len);
        if (invert) wlen = (int)power_mod(wlen, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        long long ninv = power_mod(n, MOD - 2);
        for (int i = 0; i < n; i++) {
            a[i] = (int)(a[i] * ninv % MOD);
        }
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n < 0) n = 0;
    if (n > 100000) n = 100000;

    fac[0] = 1;
    for (int i = 1; i <= n; i++) {
        fac[i] = (int)(1LL * fac[i - 1] * i % MOD);
    }
    ifac[n] = (int)power_mod(fac[n], MOD - 2);
    for (int i = n; i >= 1; i--) {
        ifac[i - 1] = (int)(1LL * ifac[i] * i % MOD);
    }
    invn[0] = 0;
    if (n >= 1) invn[1] = 1;
    for (int i = 2; i <= n; i++) {
        invn[i] = (int)(MOD - 1LL * (MOD / i) * invn[MOD % i] % MOD);
    }

    // a[k] = (-1)^k / k!
    for (int k = 0; k <= n; k++) {
        A[k] = (k & 1) ? (MOD - ifac[k]) % MOD : ifac[k];
    }

    // b[m] = (sum_{i=0..n} m^i) / m!
    B[0] = 1;  // 0^0 is taken as 1, so the sum is 1
    if (n >= 1) {
        B[1] = (int)((n + 1LL) % MOD);  // geometric ratio 1, special case
    }
    for (int m = 2; m <= n; m++) {
        long long geo = (power_mod(m, n + 1) - 1 + MOD) % MOD;
        geo = geo * invn[m - 1] % MOD;
        B[m] = (int)(geo * ifac[m] % MOD);
    }

    int need = 2 * n + 1;
    int len = 1;
    while (len < need) len <<= 1;
    ntt(A, len, false);
    ntt(B, len, false);
    for (int i = 0; i < len; i++) {
        A[i] = (int)(1LL * A[i] * B[i] % MOD);
    }
    ntt(A, len, true);

    long long ans = 0;
    long long pow2 = 1;
    for (int j = 0; j <= n; j++) {
        long long term = pow2 * fac[j] % MOD * A[j] % MOD;
        ans += term;
        if (ans >= MOD) ans -= MOD;
        pow2 = pow2 * 2 % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
