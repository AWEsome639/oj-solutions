/*
 * BZOJ 3733 / [Pa2013] Iloczyn
 * Decide whether n can be written as the product of k distinct
 * positive integers.
 *
 * Key facts
 *  - 1 may be used at most once, so the answer is
 *      f(n,k) || f(n,k-1), where f(n,j) asks for j distinct
 *      integers >= 2 with product n.
 *  - 1*2*...*13 > 1e9, hence k >= 13 is impossible.
 *  - Every factor of n is one of its divisors (at most 1344 of
 *    them for n <= 1e9), so the search walks the sorted divisor
 *    list while keeping the factors strictly increasing.
 *
 * Pruning (all conditions are necessary, so they never cut a
 * valid branch):
 *  - rem is always a divisor of n.
 *  - the cnt remaining factors are distinct and larger than
 *    "last", so their product is at least (last+1)*...*(last+cnt).
 *  - the first chosen factor d is the smallest one, so
 *    d^cnt <= rem, i.e. d <= floor(rem^(1/cnt)).
 *  - if there are fewer than cnt divisors above "last", fail.
 */
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

static const int LIM = 31623;

static int primes[3405];
static int pn = 0;
static bool comp[LIM + 2];

static void sieve() {
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) primes[pn++] = i;
        for (int j = 0; j < pn; ++j) {
            int v = primes[j] * i;
            if (v > LIM) break;
            comp[v] = true;
            if (i % primes[j] == 0) break;
        }
    }
}

/* b^e, saturated at 1e9+1 (all relevant values fit in int64). */
static long long ipow_cap(long long b, int e) {
    long long r = 1;
    for (int i = 0; i < e; ++i) {
        if (r > 1000000000LL / b) return 1000000001LL;
        r *= b;
    }
    return r;
}

/* floor(v^(1/k)) for v >= 1, k >= 2. */
static int iroot(int v, int k) {
    int r = (int)pow((double)v, 1.0 / (double)k);
    if (r < 1) r = 1;
    while (ipow_cap((long long)r + 1, k) <= (long long)v) ++r;
    while (r > 1 && ipow_cap((long long)r, k) > (long long)v) --r;
    return r;
}

static vector<int> D;   /* all divisors of n greater than 1, sorted */

/*
 * rem   : product still to be covered
 * cnt   : factors still to be chosen
 * start : first index in D that may be used
 * last  : value of the previously chosen factor (1 at the root)
 */
static bool dfs(int rem, int cnt, int start, int last) {
    if (cnt == 0) return rem == 1;
    if (cnt == 1) return rem > last;

    /* cheapest possible product of cnt distinct integers > last */
    long long need = 1;
    for (int i = 1; i <= cnt; ++i) {
        need *= (long long)(last + i);
        if (need > (long long)rem) return false;
    }

    int mx = iroot(rem, cnt);
    if (mx <= last) return false;

    int m = (int)D.size();
    for (int i = start; i < m; ++i) {
        int d = D[i];
        if (d > mx) break;
        if (rem % d) continue;
        if (dfs(rem / d, cnt - 1, i + 1, d)) return true;
    }
    return false;
}

static bool solve(int n, int k) {
    if (k <= 0) return k == 0 && n == 1;  /* empty product equals 1 */
    if (k == 1) return true;              /* the single factor is n */
    if (k == 2) return n >= 2;            /* 1 * n */
    if (k >= 13) return false;            /* 1*2*...*13 > 1e9 */

    /* factorise n */
    int x = n;
    int fp[16], fa[16], fn = 0;
    for (int i = 0; i < pn && (long long)primes[i] * primes[i] <= (long long)x; ++i) {
        if (x % primes[i] == 0) {
            int c = 0;
            while (x % primes[i] == 0) { x /= primes[i]; ++c; }
            fp[fn] = primes[i];
            fa[fn] = c;
            ++fn;
        }
    }
    if (x > 1) { fp[fn] = x; fa[fn] = 1; ++fn; }

    /* enumerate the divisors */
    vector<int> tmp;
    tmp.push_back(1);
    for (int t = 0; t < fn; ++t) {
        int sz = (int)tmp.size();
        int mult = 1;
        for (int e = 1; e <= fa[t]; ++e) {
            mult *= fp[t];
            for (int j = 0; j < sz; ++j) tmp.push_back(tmp[j] * mult);
        }
    }
    sort(tmp.begin(), tmp.end());
    D.assign(tmp.begin() + 1, tmp.end());
    if ((int)D.size() < k - 1) return false;

    if (dfs(n, k, 0, 1)) return true;
    return dfs(n, k - 1, 0, 1);
}

int main() {
    sieve();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, k;
        if (scanf("%d %d", &n, &k) != 2) break;
        puts(solve(n, k) ? "TAK" : "NIE");
    }
    return 0;
}
