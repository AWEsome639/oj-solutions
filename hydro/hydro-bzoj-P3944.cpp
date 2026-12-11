#include <bits/stdc++.h>
using namespace std;

/*
 * BZOJ 3944 Sum
 * ans1 = sum_{i=1..N} phi(i), ans2 = sum_{i=1..N} mu(i)
 * N <= 2^31-1, T <= 10.
 *
 * Identity: sum_{d<=n} phi(d)*floor(n/d) = n*(n+1)/2
 *           sum_{d<=n} mu(d)*floor(n/d)  = 1
 * => S(n) = C - sum_{i=2..n} S(n/i), grouped by equal n/i.
 * Sieve prefix sums up to L, memoise the values > L.
 * Values > L are exactly floor(N/i) for i <= N/L, indexed by i.
 */

static const int L = 5000000;
static int phiTab[L + 1];
static signed char muTab[L + 1];
static bool compTab[L + 1];
static int primes[400000];
static long long sp[L + 1];
static int sm[L + 1];

static long long curN;
static vector<long long> memoA, memoB;
static vector<char> memoDone;

struct Pair {
    long long a, b;
};

static Pair solve(long long v) {
    if (v <= (long long)L) {
        Pair r;
        r.a = sp[(int)v];
        r.b = sm[(int)v];
        return r;
    }
    long long idx = curN / v;
    if (memoDone[(size_t)idx]) {
        Pair r;
        r.a = memoA[(size_t)idx];
        r.b = memoB[(size_t)idx];
        return r;
    }
    long long ra = v * (v + 1) / 2;
    long long rb = 1;
    for (long long i = 2, j; i <= v; i = j + 1) {
        long long q = v / i;
        j = v / q;
        Pair t = solve(q);
        long long cnt = j - i + 1;
        ra -= cnt * t.a;
        rb -= cnt * t.b;
    }
    memoDone[(size_t)idx] = 1;
    memoA[(size_t)idx] = ra;
    memoB[(size_t)idx] = rb;
    Pair r;
    r.a = ra;
    r.b = rb;
    return r;
}

int main() {
    // linear sieve for phi and mu up to L
    int pc = 0;
    phiTab[1] = 1;
    muTab[1] = 1;
    for (int i = 2; i <= L; i++) {
        if (!compTab[i]) {
            primes[pc++] = i;
            phiTab[i] = i - 1;
            muTab[i] = -1;
        }
        for (int k = 0; k < pc; k++) {
            long long t = (long long)i * primes[k];
            if (t > L) break;
            compTab[(int)t] = true;
            if (i % primes[k] == 0) {
                phiTab[(int)t] = phiTab[i] * primes[k];
                muTab[(int)t] = 0;
                break;
            } else {
                phiTab[(int)t] = phiTab[i] * (primes[k] - 1);
                muTab[(int)t] = (signed char)(-muTab[i]);
            }
        }
    }
    sp[0] = 0;
    sm[0] = 0;
    for (int i = 1; i <= L; i++) {
        sp[i] = sp[i - 1] + (long long)phiTab[i];
        sm[i] = sm[i - 1] + (int)muTab[i];
    }

    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 0; tc < T; tc++) {
        long long n;
        if (scanf("%lld", &n) != 1) return 0;
        if (n <= 0) {
            printf("0 0\n");
            continue;
        }
        if (n <= (long long)L) {
            printf("%lld %d\n", sp[(int)n], sm[(int)n]);
            continue;
        }
        curN = n;
        long long k = n / (long long)L;
        if (k > 1000000) k = 1000000;
        memoA.assign((size_t)k + 2, 0);
        memoB.assign((size_t)k + 2, 0);
        memoDone.assign((size_t)k + 2, 0);
        Pair r = solve(n);
        printf("%lld %lld\n", r.a, r.b);
    }
    return 0;
}
