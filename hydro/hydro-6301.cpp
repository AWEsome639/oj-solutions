/*
 * Hydro 6301 / luogu P2257  YY's GCD
 *
 * Task: T queries, each (N,M). Count pairs (x,y) with
 *       1 <= x <= N, 1 <= y <= M and gcd(x,y) is prime.
 * Limits: T <= 1e4, N,M <= 1e7.  Answer may be large (use 64-bit).
 *
 * Derivation.
 *   Let P be the set of primes.  We want
 *       ans = sum_{x<=N} sum_{y<=M} [gcd(x,y) in P]
 *           = sum_{p in P} sum_{x<=N} sum_{y<=M} [gcd(x,y) = p].
 *   Write x = p*a, y = p*b.  Then gcd(x,y)=p  <=>  gcd(a,b)=1, so
 *       ans = sum_{p in P} sum_{a<=N/p} sum_{b<=M/p} [gcd(a,b)=1].
 *   Mobius identity: [gcd(a,b)=1] = sum_{d | gcd(a,b)} mu(d), hence
 *       ans = sum_{p in P} sum_{d>=1} mu(d) * floor(N/(p*d)) * floor(M/(p*d)).
 *   Put k = p*d.  Every pair (p,d) with p prime, d>=1 maps to one k,
 *   therefore
 *       ans = sum_{k>=1} A[k] * floor(N/k) * floor(M/k),
 *       A[k] = sum_{p | k, p prime} mu(k/p).
 *   A[] is independent of the query, so we sieve mu up to max min(N,M),
 *   build A by enumerating multiples of every prime, take prefix sums of A,
 *   and answer each query with the usual O(sqrt) block decomposition:
 *   on a block [l,r] where floor(N/k) and floor(M/k) are constant,
 *       contribution = (prefA[r] - prefA[l-1]) * floor(N/l) * floor(M/l).
 *
 * Complexity: sieve O(V), building A O(V log log V), each query
 *   O(sqrt(min(N,M))); V = max min(N,M) <= 1e7.
 * Memory: mu (1 B/entry) + A/prefix (4 B/entry) + composite flags (1 B/entry).
 *
 * Everything below is plain ASCII, C++14, scanf/printf only.
 */
#include <cstdio>
#include <algorithm>

namespace {

const int MAXV = 10000000;      /* hard limit from the statement */

signed char mu[MAXV + 1];       /* Mobius function, -1/0/1 */
unsigned char comp[MAXV + 1];   /* composite flag for the linear sieve */
int prefA[MAXV + 1];            /* A[k], then prefix sums of A */
int primes[664580];             /* pi(1e7) = 664579 */
int qn[10005], qm[10005];

}  /* namespace */

int main() {
    int T;
    if (scanf("%d", &T) != 1 || T <= 0) return 0;

    int maxv = 1;
    for (int i = 0; i < T; ++i) {
        if (scanf("%d %d", &qn[i], &qm[i]) != 2) return 0;
        int mn = qn[i] < qm[i] ? qn[i] : qm[i];
        if (mn > maxv) maxv = mn;
    }

    /* ---- linear sieve for mu ---- */
    mu[1] = 1;
    int pc = 0;
    for (int i = 2; i <= maxv; ++i) {
        if (!comp[i]) {
            primes[pc++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < pc; ++j) {
            long long v = 1LL * i * primes[j];
            if (v > maxv) break;
            comp[(int)v] = 1;
            if (i % primes[j] == 0) {
                mu[(int)v] = 0;       /* squared prime factor */
                break;
            }
            mu[(int)v] = (signed char)(-mu[i]);
        }
    }

    /* ---- A[k] = sum over primes p dividing k of mu[k/p] ---- */
    for (int k = 1; k <= maxv; ++k) prefA[k] = 0;
    for (int j = 0; j < pc; ++j) {
        int p = primes[j];
        for (int k = p; k <= maxv; k += p) prefA[k] += mu[k / p];
    }

    /* ---- prefix sums; |sum| <= sum_p maxv/p < 4*maxv, fits in int ---- */
    for (int k = 1; k <= maxv; ++k) prefA[k] += prefA[k - 1];

    /* ---- answer queries ---- */
    for (int i = 0; i < T; ++i) {
        int n = qn[i], m = qm[i];
        if (n > m) std::swap(n, m);
        long long ans = 0;
        for (int l = 1, r; l <= n; l = r + 1) {
            r = std::min(n / (n / l), m / (m / l));
            ans += 1LL * (prefA[r] - prefA[l - 1]) * (n / l) * (m / l);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
