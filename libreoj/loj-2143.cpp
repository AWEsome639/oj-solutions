// LOJ 2143 "SHOI2017" Combination Number Problem.  displayId = API id = 2143.
//
// ---------------------------------------------------------------------------
// Statement (short form)
//   Given n, p, k, r with 1 <= n <= 1e9, 2 <= p <= 2^30-1, 0 <= r < k <= 50,
//   compute
//          ( sum_{i >= 0} C(n*k, i*k + r) ) mod p.
//   With the convention C(a,b) = 0 for b > a, only i with i*k + r <= n*k
//   contribute, so the sum is finite (at most n+1 non-zero terms).
//   Time 1000 ms, memory 512 MiB, checker = lines (token compare).
//
// ---------------------------------------------------------------------------
// Model: work in the ring  R = Z_p[x] / (x^k - 1).
//
//   (1 + x)^(n*k) = sum_{j=0}^{n*k} C(n*k, j) * x^j.
//
//   In R we have x^k = 1, hence x^j = x^(j mod k).  Therefore the coefficient
//   of x^r in (1+x)^(n*k), computed in R, is exactly
//
//        sum_{j : j mod k = r} C(n*k, j) = sum_{i >= 0} C(n*k, i*k + r),
//
//   which is the required answer.  This is an equality, not an approximation:
//   reducing modulo x^k - 1 just groups the monomials by exponent mod k.
//
// Algorithm: binary exponentiation of (1+x) in R.
//   e = n*k can be as large as 5e10, so e has at most 36 bits.
//   A ring multiplication is a cyclic convolution:
//        out[(i+j) mod k] += a[i] * b[j]
//   which costs k^2 products.  The base polynomial is 1 + x, i.e. base[0] = 1,
//   base[1] = 1 when k >= 2.  The running product starts as 1 (cur[0] = 1).
//
//   k = 1 is the only degenerate case: x = 1 in R, so 1 + x = 2 and the answer
//   is 2^(n*k) mod p.  Setting base[0] = 2 (and NOT writing base[1]) handles it
//   uniformly.  Forgetting this case is exactly the 90-point trap: it makes
//   the code output 1 instead of 2^n whenever k = 1.
//
//   Primality of p is never used; there is no division or inverse anywhere,
//   so composite p is fine (p = 2^30-1 = 32767 * 32769 is a valid input).
//
// Overflow: every residue is < p <= 2^30-1 < 1.074e9.  One product is
//   < 1.153e18, and adding a residue keeps it < 1.155e18 < 9.22e18 = INT64_MAX,
//   therefore reducing after every added term with 64-bit integers is safe.
//
// Complexity: O(k^2 * log(n*k)) time (about 54 ring multiplications at worst,
//   i.e. < 1.4e5 multiplications), O(k) memory.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>

static int g_k;                 // k, 1 <= k <= 50
static long long g_mod;         // p, 2 <= p <= 2^30-1
static long long g_buf1[50];    // running product
static long long g_buf2[50];    // current power of (1+x)
static long long g_buf3[50];    // temporary result of a multiplication

// out = a * b in Z_p[x] / (x^k - 1); a, b and out are distinct buffers.
static void ring_mul(const long long *a, const long long *b, long long *out) {
    for (int i = 0; i < g_k; ++i) out[i] = 0;
    for (int i = 0; i < g_k; ++i) {
        if (a[i] == 0) continue;
        for (int j = 0; j < g_k; ++j) {
            int t = i + j;
            if (t >= g_k) t -= g_k;
            out[t] = (out[t] + a[i] * b[j]) % g_mod;
        }
    }
}

int main(void) {
    long long n, mod;
    int k, r;
    if (scanf("%lld %lld %d %d", &n, &mod, &k, &r) != 4) return 0;
    if (k <= 0 || r < 0 || r >= k) return 0;   // outside the stated constraints
    g_k = k;
    g_mod = mod;

    long long *cur = g_buf1;    // 1
    long long *base = g_buf2;   // 1 + x
    long long *tmp = g_buf3;

    memset(g_buf1, 0, sizeof(g_buf1));
    memset(g_buf2, 0, sizeof(g_buf2));
    memset(g_buf3, 0, sizeof(g_buf3));

    cur[0] = 1 % mod;
    if (k == 1) {
        base[0] = 2 % mod;      // x == 1, so 1 + x == 2
    } else {
        base[0] = 1 % mod;
        base[1] = 1 % mod;
    }

    long long e = n * (long long)k;
    while (e > 0) {
        if (e & 1LL) {
            ring_mul(cur, base, tmp);
            long long *sw = cur; cur = tmp; tmp = sw;
        }
        e >>= 1;
        if (e > 0) {
            ring_mul(base, base, tmp);
            long long *sw = base; base = tmp; tmp = sw;
        }
    }

    printf("%lld\n", cur[r] % mod);
    return 0;
}
