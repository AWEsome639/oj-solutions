#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

/* UOJ #625  matrix reconstruction:
   given b[i][j] = a[i][j]+a[i][j+1]+a[i+1][j]+a[i+1][j+1], find a in [0,LIM]^,
   or declare it impossible.
   Model: every solution of the linear system is
       a[i][j] = (+/-)(s_i - r_j) + C[i-1][j-1],
   where C is the alternating 2-D prefix sum of b and the sign is + iff i+j
   is even; r_1 = 0 is a normalisation (shifting all s,r by the same value
   changes nothing).  Bounds on a turn into difference constraints
       x_i - r_j in [lo,hi]  (x_i = s_i)
   which are solved by Bellman-Ford from a virtual source.  Feasible over the
   reals <=> feasible over the integers (network matrix), and the BF bounds
   make every cell automatically inside [0,LIM]. */

#ifndef LIMV
#define LIMV 1000000
#endif
static const long long LIM = (long long)LIMV;

static char obuf[1 << 16];
static int olen = 0;
static inline void oflush(void) { if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
static inline void oput(const char *s, int len) {
    if (len > (int)sizeof(obuf) - olen) oflush();
    if (len > (int)sizeof(obuf)) { fwrite(s, 1, len, stdout); return; }
    memcpy(obuf + olen, s, len); olen += len;
}
static inline void oputs(const char *s) { int l = 0; while (s[l]) ++l; oput(s, l); }
static inline void oint(long long v) {
    char tmp[24]; int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
    char o[24];
    for (int i = 0; i < t; ++i) o[i] = tmp[t - 1 - i];
    oput(o, t);
}

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    if (T < 1 || T > 10) abort();
    int W = 302;
    std::vector<long long> BB((size_t)302 * 302), bb((size_t)302 * 302);
    std::vector<long long> HI((size_t)302 * 302), LO((size_t)302 * 302), LOt((size_t)302 * 302);
    std::vector<long long> x(302), y(302), A((size_t)302 * 302);
    for (int tc = 0; tc < T; ++tc) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) abort();
        if (n < 2 || n > 300 || m < 2 || m > 300) abort();
        W = m + 1;
        std::fill(bb.begin(), bb.begin() + (size_t)(n + 1) * W, 0LL);
        std::fill(BB.begin(), BB.begin() + (size_t)(n + 1) * W, 0LL);
        for (int i = 1; i <= n - 1; ++i)
            for (int j = 1; j <= m - 1; ++j) {
                long long v;
                if (scanf("%lld", &v) != 1) abort();
                if (v < 0 || v > 4000000) abort();
                bb[(size_t)i * W + j] = v;
            }
        for (int i = 1; i <= n - 1; ++i)
            for (int j = 1; j <= m - 1; ++j)
                BB[(size_t)i * W + j] = bb[(size_t)i * W + j]
                    - BB[(size_t)(i - 1) * W + j]
                    - BB[(size_t)i * W + (j - 1)]
                    - BB[(size_t)(i - 1) * W + (j - 1)];
        /* C[i][j] = BB[i-1][j-1];  build interval table (flat, n*m) */
        for (int i = 1; i <= n; ++i) {
            const long long *crow = &BB[(size_t)(i - 1) * W];
            size_t base = (size_t)(i - 1) * m;
            for (int j = 1; j <= m; ++j) {
                long long C = crow[j - 1];
                long long lo, hi;
                if (((i + j) & 1) == 0) { lo = -C; hi = LIM - C; }
                else { lo = C - LIM; hi = C; }
                LO[base + j - 1] = lo; HI[base + j - 1] = hi;
                LOt[(size_t)(j - 1) * n + (i - 1)] = lo;
            }
        }
        for (int i = 0; i <= n; ++i) x[i] = 0;
        for (int j = 0; j <= m; ++j) y[j] = 0;
        int cap = n + m + 2;
        bool settled = false;
        for (int rd = 0; rd < cap; ++rd) {
            bool ch = false;
            for (int i = 1; i <= n; ++i) {
                const long long *hi = &HI[(size_t)(i - 1) * m];
                long long best = x[i];
                for (int j = 1; j <= m; ++j) {
                    long long cand = y[j] + hi[j - 1];
                    if (cand < best) best = cand;
                }
                if (best < x[i]) { x[i] = best; ch = true; }
            }
            for (int j = 1; j <= m; ++j) {
                const long long *lo = &LOt[(size_t)(j - 1) * n];
                long long best = y[j];
                for (int i = 1; i <= n; ++i) {
                    long long cand = x[i] - lo[i - 1];
                    if (cand < best) best = cand;
                }
                if (best < y[j]) { y[j] = best; ch = true; }
            }
            if (!ch) { settled = true; break; }
        }
        if (!settled) { oputs("NO\n"); continue; }
        long long sh = y[1];
        for (int i = 1; i <= n; ++i) x[i] -= sh;
        for (int j = 1; j <= m; ++j) y[j] -= sh;
        bool ok = true;
        for (int i = 1; i <= n && ok; ++i)
            for (int j = 1; j <= m; ++j) {
                long long C = BB[(size_t)(i - 1) * W + (j - 1)];
                long long v = x[i] - y[j];
                long long a = (((i + j) & 1) ? -v : v) + C;
                if (a < 0 || a > LIM) { ok = false; break; }
                A[(size_t)i * W + j] = a;
            }
        if (ok) {
            for (int i = 1; i + 1 <= n && ok; ++i)
                for (int j = 1; j + 1 <= m; ++j) {
                    long long s = A[(size_t)i * W + j] + A[(size_t)i * W + j + 1]
                                + A[(size_t)(i + 1) * W + j] + A[(size_t)(i + 1) * W + j + 1];
                    if (s != bb[(size_t)i * W + j]) { ok = false; break; }
                }
        }
        if (!ok) abort();
        oputs("YES\n");
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                if (j > 1) oput(" ", 1);
                oint(A[(size_t)i * W + j]);
            }
            oput("\n", 1);
        }
    }
    oflush();
    return 0;
}
