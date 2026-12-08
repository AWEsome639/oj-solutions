/*
  LOJ #2145 - SHOI2017 "Break Up Is A Wish" (title romanised: ASCII rule)
  (API problem id = 2145, display id = 2145)

  Model and proof sketch
  ----------------------
  Lamps 1..n, switches 1..n.  Switch i toggles exactly the lamps whose index
  divides i.  Work over GF(2): let M[i] be the n-bit mask of divisors of i.
  Pressing switch i adds M[i] to the lamp vector.  Since M[i] has bit i set
  and no bit above i, the matrix is triangular with a unit diagonal, hence
  invertible: every reachable lamp vector has a UNIQUE parity set T of
  switches, and the minimum number of operations is exactly |T|.

  Greedy (forced) construction of T: scan i = n..1.  Lamp i is affected only
  by switches that are multiples of i, i.e. only by switches >= i.  All
  switches > i are already fixed, so the state of lamp i is final; if it is
  on we must press i, otherwise we must not.  Thus T is unique and the greedy
  is not a heuristic but an exact membership test.

  Expected value, lumped by j = |T|:
  Pressing a uniformly random switch i changes the unique solution set to
  T xor {i}; therefore j changes by +1 with probability (n-j)/n and by -1
  with probability j/n.  With the optimal shortcut "if j <= k finish in j
  operations" this gives, for f[j] = expected operations from a state whose
  minimum is j,
        f[j] = j                                   for 0 <= j <= k,
        f[j] = 1 + (j/n) f[j-1] + ((n-j)/n) f[j+1]  for j > k.
  Put g[j] = f[j] - f[j-1].  Multiplying the recurrence by n and collecting
  differences gives  j*g[j] = n + (n-j)*g[j+1]  (1 <= j <= n-1), and for
  j = n the equation is f[n] = 1 + f[n-1], i.e. g[n] = 1.  Hence
        g[n] = 1,  g[j] = (n + (n-j) g[j+1]) / j   (downwards),
        f[cnt] = k + sum_{j=k+1..cnt} g[j]         (f[k] = k).
  All divisions are by j <= n <= 100000 < 100003 = the modulus, which is
  prime, so modular inverses exist.

  The answer is f[cnt] * n! modulo 100003 (the statement guarantees this is
  an integer; conceptually every denominator divides n!).

  Complexity: O(n log n) for the divisor toggles (sum of d(i) over pressed i,
  at most O(n log n)) plus O(n) for g[] and n!: time O(n log n), memory O(n).
*/

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

const int MOD = 100003;
const int MAXN = 100005;

static int n, k;
static int a[MAXN];
static int inv[MAXN];

int main(void) {
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    /* ---- step 1: unique minimum operation set, by the forced scan ---- */
    int cnt = 0;
    for (int i = n; i >= 1; i--) {
        if (a[i]) {
            cnt++;
            for (int d = 1; (long long)d * d <= i; d++) {
                if (i % d == 0) {
                    a[d] ^= 1;
                    if (d != i / d) a[i / d] ^= 1;
                }
            }
        }
    }

    /* ---- step 2: n! mod MOD ---- */
    long long fact = 1;
    for (int i = 2; i <= n; i++) fact = fact * i % MOD;

    /* ---- step 3: f[cnt] mod MOD ---- */
    long long fval;
    if (cnt <= k) {
        fval = cnt % MOD;   /* f[j] = j on the shortcut region */
    } else {
        inv[1] = 1;
        for (int i = 2; i <= n; i++) {
            inv[i] = (int)((MOD - (long long)(MOD / i) * inv[MOD % i] % MOD) % MOD);
        }
        long long gnext = 1;      /* g[n] = 1 */
        long long sum = 0;
        if (n <= cnt) sum = 1;    /* include g[n] */
        for (int i = n - 1; i >= k + 1; i--) {
            long long gi = (long long)((n + (long long)(n - i) * gnext) % MOD)
                           * inv[i] % MOD;
            gnext = gi;
            if (i <= cnt) sum = (sum + gi) % MOD;
        }
        fval = (k + sum) % MOD;
    }

    long long ans = fval * fact % MOD;
    printf("%lld\n", ans);
    return 0;
}
