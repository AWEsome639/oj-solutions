// largest x with k^x | n!: factor k, answer = min over p|k of v_p(n!) / e_p
#include <cstdio>
#include <cstring>

static const int PLIM = 3162280;
static bool comp[PLIM + 1];
static int primes[230000];
static int pcnt = 0;

static void sieve() {
    for (int i = 2; i <= PLIM; ++i) {
        if (!comp[i]) {
            primes[pcnt++] = i;
            if ((long long)i * i <= PLIM)
                for (long long j = (long long)i * i; j <= PLIM; j += i) comp[j] = true;
        }
    }
}

int main() {
    sieve();
    unsigned long long n, k;
    while (scanf("%llu %llu", &n, &k) == 2) {
        unsigned long long best = ~0ULL;
        unsigned long long rem = k;
        for (int i = 0; i < pcnt; ++i) {
            long long p = primes[i];
            if (p * p > (long long)rem) break;
            if (rem % p) continue;
            int e = 0;
            while (rem % p == 0) { rem /= p; ++e; }
            unsigned long long v = 0, t = n;
            while (t) { t /= (unsigned long long)p; v += t; }
            unsigned long long cand = v / e;
            if (cand < best) best = cand;
        }
        if (rem > 1) {            /* the remaining cofactor is a prime with exponent 1 */
            unsigned long long v = 0, t = n;
            while (t) { t /= rem; v += t; }
            if (v < best) best = v;
        }
        printf("%llu\n", best);
    }
    return 0;
}
