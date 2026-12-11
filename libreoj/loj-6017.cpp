// Shlw loves matrix I: linear recurrence via polynomial power modulo the characteristic polynomial
#include <cstdio>
#include <cstring>

static const int MAXK = 2005;
static const unsigned long long MOD = 1000000007ULL;
static const unsigned long long LIM = 8000000000000000000ULL;

static int k;
static unsigned long long coef[MAXK];      /* a_1..a_k */
static unsigned long long ini[MAXK];       /* h_0..h_{k-1} */
static unsigned long long buf[2 * MAXK];
static unsigned long long c1[MAXK], c2[MAXK], c3[MAXK];

static void multiply(const unsigned long long *x, const unsigned long long *y,
                     unsigned long long *out) {
    memset(buf, 0, sizeof(unsigned long long) * (2 * k));
    for (int i = 0; i < k; ++i) {
        if (!x[i]) continue;
        for (int j = 0; j < k; ++j) {
            if (!y[j]) continue;
            if (buf[i + j] >= LIM) buf[i + j] %= MOD;
            buf[i + j] += x[i] * y[j];
        }
    }
    for (int i = 2 * k - 2; i >= k; --i) {
        if (!buf[i]) continue;
        unsigned long long c = buf[i] % MOD;
        for (int j = 1; j <= k; ++j) {
            if (buf[i - j] >= LIM) buf[i - j] %= MOD;
            buf[i - j] += c * coef[j];
        }
    }
    for (int i = 0; i < k; ++i) out[i] = buf[i] % MOD;
}

int main() {
    long long n;
    if (scanf("%lld %d", &n, &k) != 2) return 0;
    for (int i = 1; i <= k; ++i) {
        long long v;
        scanf("%lld", &v);
        v %= (long long)MOD;
        if (v < 0) v += (long long)MOD;
        coef[i] = (unsigned long long)v;
    }
    for (int i = 0; i < k; ++i) {
        long long v;
        scanf("%lld", &v);
        v %= (long long)MOD;
        if (v < 0) v += (long long)MOD;
        ini[i] = (unsigned long long)v;
    }
    if (n < k) { printf("%llu\n", ini[n]); return 0; }

    memset(c1, 0, sizeof(c1));
    c1[0] = 1;                             /* polynomial 1 */
    memset(c2, 0, sizeof(c2));
    if (k == 1) c2[0] = coef[1];           /* x mod (x-a1) = a1 */
    else c2[1] = 1;                        /* polynomial x */

    unsigned long long e = (unsigned long long)n;
    while (e) {
        if (e & 1ULL) { multiply(c1, c2, c3); memcpy(c1, c3, sizeof(unsigned long long) * k); }
        e >>= 1;
        if (e) { multiply(c2, c2, c3); memcpy(c2, c3, sizeof(unsigned long long) * k); }
    }
    unsigned long long ans = 0;
    for (int i = 0; i < k; ++i) ans = (ans + c1[i] * ini[i]) % MOD;
    printf("%llu\n", ans);
    return 0;
}
