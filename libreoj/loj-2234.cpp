/* LOJ 2234  "JLOI2014" Cong Ming De Yan Zi  (sigma(n) = S, S <= 2e9)
 *
 * Problem: k test cases (k <= 100) given until EOF, each one integer S.
 * Print m, then the m integers n (ascending) with sigma(n) = S, where sigma
 * is the sum of all positive divisors.
 *
 * Idea (prime factorization + DFS over primes in increasing order)
 * ---------------------------------------------------------------
 * If n = prod p_i^{e_i} then sigma(n) = prod (1 + p_i + ... + p_i^{e_i})
 * because sigma is multiplicative over coprime factors.
 * So we try to peel off, in increasing order of primes, one complete factor
 * (1 + p + ... + p^e) at a time, dividing it out of the remaining S.
 *
 * State of dfs(lastIdx, rem, cur): we already fixed prime factors with values
 * <= primes[lastIdx]; the product built so far is cur, and the required value
 * of sigma for the still unfixed part is rem.
 *
 * At a node there are exactly two ways to finish:
 *   (a) rem == 1  -> the part is empty; cur is an answer.
 *   (b) the unfixed part is exactly one prime q, contributing q+1, thus
 *       q = rem-1; if rem-1 is prime and rem-1 > primes[lastIdx] (primes must
 *       be strictly increasing), then cur * q is an answer.
 *
 * Why enumerating only primes with p*p <= rem is enough
 * -----------------------------------------------------
 * Suppose p > sqrt(rem) is used with exponent e >= 1. Then p+1 <=
 * 1+p+...+p^e <= rem. If e >= 2 then rem >= p^2 contradiction, so e = 1 and
 * the leftover after dividing by (1+p) is rem/(1+p) < rem/(1+sqrt(rem)) <
 * sqrt(rem) < p. Every prime factor of the leftover must be > p (increasing
 * order), so the leftover can only be 1, i.e. this case is exactly (b).
 * Hence all primes that still need the loop satisfy p*p <= rem.
 *
 * Every n with sigma(n) = S is generated exactly once: its prime factors have
 * a unique increasing order, and at each node the branch is determined by the
 * largest distinct prime; the two finishing cases are disjoint.
 *
 * Complexity: S <= 2e9 needs primes up to sqrt(2e9) ~ 44722 only (sieve to
 * 1e5); the DFS visits O(number of factor chains), tiny for S <= 2e9.
 */
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

typedef long long ll;

static const int PLIM = 100000;                    /* > sqrt(2e9) = 44721.4 */
static std::vector<int> primes;
static ll ans[100005];
static int anscnt;

static void buildPrimes() {
    std::vector<char> comp(PLIM + 1, 0);
    for (int i = 2; i <= PLIM; i++) {
        if (!comp[i]) primes.push_back(i);
        for (size_t j = 0; j < primes.size(); j++) {
            if ((ll)primes[j] * i > PLIM) break;
            comp[primes[j] * i] = 1;
            if (i % primes[j] == 0) break;
        }
    }
}

/* x <= 2e9 <= PLIM^2, so trial division by primes up to sqrt(x) is exact. */
static bool isPrime(ll x) {
    if (x < 2) return false;
    for (size_t i = 0; i < primes.size(); i++) {
        ll p = primes[i];
        if (p * p > x) break;
        if (x % p == 0) return false;
    }
    return true;
}

static void dfs(int lastIdx, ll rem, ll cur) {
    if (rem == 1) {                                /* case (a) */
        ans[anscnt++] = cur;
        return;
    }
    ll q = rem - 1;                                /* case (b) */
    ll lastP = (lastIdx < 0) ? 1 : (ll)primes[lastIdx];
    if (q > lastP && isPrime(q)) ans[anscnt++] = cur * q;

    for (int i = lastIdx + 1; i < (int)primes.size(); i++) {
        ll p = primes[i];
        if (p * p > rem) break;
        ll sum = 1 + p;                            /* 1 + p + ... + p^e */
        ll pw = p;                                 /* p^e */
        while (sum <= rem) {
            if (rem % sum == 0) dfs(i, rem / sum, cur * pw);
            pw *= p;                               /* cur*pw and sum stay */
            sum += pw;                             /* within ~4e13, no ovf  */
        }
    }
}

int main() {
    buildPrimes();
    ll S;
    while (scanf("%lld", &S) == 1) {
        anscnt = 0;
        dfs(-1, S, 1);
        std::sort(ans, ans + anscnt);
        printf("%d\n", anscnt);
        if (anscnt > 0) {
            for (int i = 0; i < anscnt; i++) {
                if (i) putchar(' ');
                printf("%lld", ans[i]);
            }
            putchar('\n');
        }
    }
    return 0;
}
