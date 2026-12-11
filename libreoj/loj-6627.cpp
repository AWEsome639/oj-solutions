#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;

typedef long long i64;

int main() {
    i64 N;
    scanf("%lld", &N);
    int lim = (int)sqrtl((long double)N);
    while ((i64)(lim + 1) * (lim + 1) <= N) ++lim;
    while ((i64)lim * lim > N) --lim;

    vector<int> spf(lim + 1, 0), phi(lim + 1, 0), primes;
    phi[1] = 1;
    for (int i = 2; i <= lim; ++i) {
        if (!spf[i]) { spf[i] = i; phi[i] = i - 1; primes.push_back(i); }
        for (size_t k = 0; k < primes.size(); ++k) {
            int p = primes[k];
            i64 v = (i64)i * p;
            if (v > lim) break;
            spf[(int)v] = p;
            if (p == spf[i]) { phi[(int)v] = phi[i] * p; break; }
            phi[(int)v] = phi[i] * (p - 1);
        }
    }

    i64 ans = N;  /* ratio 1: equilateral triangles */
    for (int n = 2; n <= lim; ++n) {
        double t = (double)n * 0.6180339887498949;
        int m0 = (int)t + 1;
        while ((i64)m0 * (m0 + n) <= (i64)n * n) ++m0;
        while (m0 - 1 >= 1 && (i64)(m0 - 1) * (m0 - 1 + n) > (i64)n * n) --m0;
        if (m0 < 1) m0 = 1;
        if (m0 > n - 1) continue;

        int x = n, pr[10], k = 0;
        while (x > 1) {
            int p = spf[x];
            pr[k++] = p;
            while (x % p == 0) x /= p;
        }
        i64 bad = 0;  /* count in [1,m0-1] that are NOT coprime to n */
        for (int mask = 1; mask < (1 << k); ++mask) {
            int d = 1, bits = 0;
            for (int b = 0; b < k; ++b)
                if (mask >> b & 1) { d *= pr[b]; ++bits; }
            i64 c = (m0 - 1) / d;
            if (bits & 1) bad += c; else bad -= c;
        }
        i64 g = phi[n] - ((m0 - 1) - bad);
        if (g > 0) ans += (N / ((i64)n * n)) * g;
    }
    printf("%lld\n", ans);
    return 0;
}
