// LOJ #2131 "NOI2015" Sushi Dinner
// Count assignments of every value x in [2, n] to one of {G, W, neither}
// such that gcd(a, b) == 1 for every a in G and every b in W; answer mod p.
//
// Idea:
//   Let S = {2, 3, 5, 7, 11, 13, 17, 19} (all primes <= sqrt(500)).
//   Every x <= 500 has at most one prime factor larger than 19, because
//   23 * 23 = 529 > 500.  Call it large(x) (large(x) = 1 if none).
//   Numbers sharing the same large prime q > 19 must all be assigned to the
//   same side (or be skipped): if one went to G and another to W their gcd
//   would be divisible by q.  Numbers with large(x) = 1 never constrain each
//   other through a large prime, so each is its own group.
//   The only remaining cross constraints come from primes in S, so a state is
//   a pair of disjoint masks (mg, mw): primes of S used by G / by W.
//
//   dp[mg][mw] = number of ways to process the groups seen so far.
//   For one group, f = ways in which every chosen element of the group goes
//   to G, g = same for W; both start from dp, then each element of the group
//   is folded in (chosen or skipped).  Since W is untouched while building f
//   (and vice versa), f and g share exactly one common case: nothing from the
//   group is chosen, which is counted once in dp.  Hence
//       dp[mg][mw] = f[mg][mw] + g[mg][mw] - dp_old[mg][mw]  (mod p).
//
//   In-place transitions: pairs are enumerated with mg descending and mw
//   descending inside each mg block, so a target state is always met before
//   it is used as a source (target mg = mg|m >= mg, target mw = mw|m >= mw).
//
// Complexity: O(n * 3^8) states, O(1) memory per state (~0.8 MB total).

#include <cstdio>
#include <cstring>

static const int NP = 8;
static const int PR[NP] = {2, 3, 5, 7, 11, 13, 17, 19};
static const int MS = 256;          // 2^8 masks
static const int SZ = 256 * 256;    // flat dp[mg * 256 + mw]

static unsigned int dp[SZ], f[SZ], g[SZ];
static unsigned int modp;

static int pa[6600], pb[6600], pcnt; // valid disjoint pairs, mg desc / mw desc

// Fold one element with small-prime mask m into arr, assigning it to side
// "A" (the side whose mask is the first component).  arr[k] += arr[j] with
// k >= j, and processing order (descending) guarantees k was used as a
// source before it is written.
static void transA(unsigned int *arr, int m) {
    for (int i = 0; i < pcnt; ++i) {
        int a = pa[i], b = pb[i];
        if (m & b) continue;             // would share a small prime across sides
        int j = a * MS + b;
        int k = (a | m) * MS + b;
        unsigned int v = arr[j];
        if (!v) continue;
        unsigned int t = arr[k] + v;     // both < p, so t < 2p <= 2e9
        if (t >= modp) t -= modp;
        arr[k] = t;
    }
}

static void transB(unsigned int *arr, int m) {
    for (int i = 0; i < pcnt; ++i) {
        int a = pa[i], b = pb[i];
        if (m & a) continue;
        int j = a * MS + b;
        int k = a * MS + (b | m);
        unsigned int v = arr[j];
        if (!v) continue;
        unsigned int t = arr[k] + v;
        if (t >= modp) t -= modp;
        arr[k] = t;
    }
}

static void mergeGroup(void) {
    for (int i = 0; i < pcnt; ++i) {
        int id = pa[i] * MS + pb[i];
        unsigned int t = (unsigned int)(((unsigned long long)f[id] + g[id]) % modp);
        t = (unsigned int)(((unsigned long long)t + modp - dp[id]) % modp);
        dp[id] = t;
    }
}

int main(void) {
    int n;
    unsigned long long pp;
    if (scanf("%d %llu", &n, &pp) != 2) return 0;
    modp = (unsigned int)pp;            // 1 <= p <= 1e9

    pcnt = 0;
    for (int a = MS - 1; a >= 0; --a)
        for (int b = MS - 1; b >= 0; --b)
            if ((a & b) == 0) { pa[pcnt] = a; pb[pcnt] = b; ++pcnt; }

    for (int i = 0; i < SZ; ++i) dp[i] = 0;
    dp[0] = (unsigned int)(1ULL % pp);

    // Group the values by their large prime factor (1 = no large factor).
    static int head[501], nxt[501], msk[501];
    for (int i = 0; i <= 500; ++i) head[i] = -1;
    for (int x = 2; x <= n; ++x) {
        int y = x, m = 0;
        for (int i = 0; i < NP; ++i) {
            if (y % PR[i] == 0) {
                m |= (1 << i);
                while (y % PR[i] == 0) y /= PR[i];
            }
        }
        msk[x] = m;
        int key = y;                    // 1 or a prime > 19
        nxt[x] = head[key];
        head[key] = x;
    }

    // Key 1: every such value is independent, use a group of size one.
    for (int x = head[1]; x != -1; x = nxt[x]) {
        memcpy(f, dp, sizeof(dp));
        memcpy(g, dp, sizeof(dp));
        transA(f, msk[x]);
        transB(g, msk[x]);
        mergeGroup();
    }
    // Keys > 19: one common large prime, all chosen elements on one side.
    for (int key = 23; key <= 500; ++key) {
        if (head[key] == -1) continue;
        memcpy(f, dp, sizeof(dp));
        memcpy(g, dp, sizeof(dp));
        for (int x = head[key]; x != -1; x = nxt[x]) {
            transA(f, msk[x]);
            transB(g, msk[x]);
        }
        mergeGroup();
    }

    unsigned long long ans = 0;
    for (int i = 0; i < pcnt; ++i) {
        ans += dp[pa[i] * MS + pb[i]];
        if (ans >= (unsigned long long)modp * 4096ULL) ans %= modp;
    }
    printf("%llu\n", ans % modp);
    return 0;
}
