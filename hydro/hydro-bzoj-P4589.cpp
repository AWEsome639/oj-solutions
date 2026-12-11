// Hydro bzoj-P4589 "Hard Nim" (BZOJ 4589, Topcoder SRM 518 Div1 Hard).
// Count ordered n-tuples of primes p_i <= m whose xor is 0, modulo 1e9+7.
// XOR convolution via FWT: if A[x] = [x is prime <= m], the answer is the
// coefficient of x^0 in A^n (xor convolution), i.e. (1/L) * sum_i FWT(A)[i]^n.
// After FWT every value is a sum of at most pi(50000)=5133 signed ones, so it
// stays small and fits int; only the exponentiation is done modulo MOD.
// n can be 1e9: it is used only as an exponent, never as an array size.
#include <cstdio>
#include <cstring>

typedef long long ll;
static const int MOD = 1000000007;
static const int MAXM = 50000;
static const int MAXL = 1 << 16;
static const int MAXP = 6000;
static const int OFF = 5200;          // offset for signed FWT values
static const int VSZ = 2 * OFF + 1;

static int a[MAXL];
static int memo[VSZ];
static int primes[MAXP];
static int pc = 0;
static bool comp[MAXM + 1];
static int invpow2[20];

static void sieve() {
    for (int i = 2; i <= MAXM; ++i) {
        if (!comp[i]) {
            primes[pc++] = i;
            if (i <= MAXM / i)
                for (int j = i * i; j <= MAXM; j += i) comp[j] = true;
        }
    }
}

static int modpow(int base, int e) {
    ll r = 1, b = base;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

int main() {
    sieve();
    invpow2[0] = 1;
    for (int i = 1; i < 20; ++i) invpow2[i] = (int)((ll)invpow2[i - 1] * ((MOD + 1) / 2) % MOD);
    int n, m;
    while (scanf("%d %d", &n, &m) == 2) {
        int L = 1;
        while (L <= m) L <<= 1;
        memset(a, 0, sizeof(int) * L);
        for (int i = 0; i < pc && primes[i] <= m; ++i) a[primes[i]] = 1;
        // Fast Walsh-Hadamard transform over xor.
        for (int len = 1; len < L; len <<= 1) {
            for (int i = 0; i < L; i += len << 1) {
                for (int j = 0; j < len; ++j) {
                    int u = a[i + j], v = a[i + j + len];
                    a[i + j] = u + v;
                    a[i + j + len] = u - v;
                }
            }
        }
        memset(memo, 0xff, sizeof(memo));
        ll sum = 0;
        for (int i = 0; i < L; ++i) {
            int v = a[i];
            int id = v + OFF;
            int t = memo[id];
            if (t < 0) {
                t = modpow(v < 0 ? v + MOD : v, n);
                memo[id] = t;
            }
            sum += t;
        }
        sum %= MOD;
        int lg = 0;
        while ((1 << lg) < L) ++lg;
        int ans = (int)(sum * invpow2[lg] % MOD);
        printf("%d\n", ans);
    }
    return 0;
}
