// LOJ #6432 PKUSC2018 -- Real Ranking (the true ranking of each player)
// ---------------------------------------------------------------------------
// Statement (verbatim meaning):
//   n players, score A_i >= 0, rank of i = #{ j : score_j >= score_i } (ties count).
//   Exactly k players (k < n) have their score DOUBLED (unknown which).
//   For every i, count how many of the C(n,k) doubling-sets leave rank_i unchanged.
//   Output each answer modulo 998244353.
//
// ---------------------------------------------------------------------------
// Notation: for a fixed player i let v = A_i.  Original rank of i is
//   R = #{ j : A_j >= v }        (i itself is included, since A_i = v).
// Two disjoint cases, because player i itself is either doubled or not.
//
// CASE A (i is NOT doubled): B_i = v, so rank of i after the accident is
//   rank_i' = #{ j : B_j >= v }.
//   * A_j >= v   =>  B_j = A_j or 2A_j, both >= v      : always counted (1).
//   * A_j <  v   =>  B_j = A_j (< v) if not doubled,
//                    B_j = 2A_j (>= v iff A_j >= ceil(v/2)) if doubled.
//   Hence rank_i' = R + #{ doubled j : ceil(v/2) <= A_j < v }.
//   rank is preserved  <=>  no j with ceil(v/2) <= A_j < v is doubled.
//   (Note A_j < v there, so j != i; i is already excluded by case A.)
//   Let c = #{ j != i : ceil(v/2) <= A_j < v }.  Then i is fixed as not doubled,
//   those c players are forced as not doubled, and we need to choose exactly k
//   doubled players out of the remaining n-1-c players  =>  ways = C(n-1-c, k).
//
// CASE B (i IS doubled): B_i = 2v, so rank of i after is
//   rank_i' = #{ j : B_j >= 2v }.
//   * A_j >= 2v            =>  counted (1) regardless.
//   * v <= A_j < 2v        =>  counted iff j is doubled (2A_j >= 2v).
//   * A_j < v              =>  never counted (A_j < v < 2v, 2A_j < 2v).
//   Original rank of i = #{ j : A_j >= v } = (count of A_j >= 2v) + (count of
//   v <= A_j < 2v), and the "+1 for i" is the same on both sides, so
//   rank preserved  <=>  ALL players with v <= A_j < 2v are doubled.
//   Let m = #{ j != i : v <= A_j < 2v }.  Then i and all those m are doubled;
//   we need k-1-m more doubled players among the remaining n-1-m players
//   =>  ways = C(n-1-m, k-1-m).
//
//   Boundary v = 0: 2v = 0, the half-open interval [v,2v) = [0,0) is EMPTY,
//   so i itself is NOT inside it.  m must be 0 (not count-1); code handles this.
//
// Answer_i = ( CASE A + CASE B ) mod 998244353.
// Both counts are obtained with sorted array + binary search, so the whole
// solution is O(n log n) time and O(n) memory.  k < n, A_i <= 1e9 <= MOD,
// and MOD = 998244353 is prime, so factorial inverses (Fermat) are valid.
//
// Nothing is clamped or silently fixed: every branch is a case of the
// classification above; C(.,.) returns 0 exactly when the required number of
// doubled players does not fit.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <algorithm>

using namespace std;

static const long long MOD = 998244353LL;
static const int MAXN = 100005;

int n, k;
int a[MAXN];
long long srt[MAXN];
long long fact[MAXN], invFact[MAXN];

static long long pw(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

// C(nn, kk) mod MOD; 0 when kk is out of [0, nn].
static long long C(long long nn, long long kk) {
    if (nn < 0 || kk < 0 || kk > nn) return 0;
    return fact[nn] * invFact[kk] % MOD * invFact[nn - kk] % MOD;
}

static inline int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * sgn;
}

int main() {
    n = readInt();
    k = readInt();
    for (int i = 0; i < n; ++i) a[i] = readInt();
    for (int i = 0; i < n; ++i) srt[i] = a[i];
    sort(srt, srt + n);

    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % MOD;
    invFact[n] = pw(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) invFact[i - 1] = invFact[i] * i % MOD;

    long long *lo = srt, *hi = srt + n;
    for (int i = 0; i < n; ++i) {
        long long v = a[i];
        long long half = (v + 1) / 2;          // ceil(v/2)
        long long twov = 2 * v;

        // CASE A: i not doubled.
        // c = #{ j != i : ceil(v/2) <= A_j < v }.  i has A_i = v, never inside.
        long long c = (long long)(lower_bound(lo, hi, v) - lower_bound(lo, hi, half));
        long long ansA = C((long long)n - 1 - c, k);

        // CASE B: i doubled.
        // tot = #{ j : v <= A_j < 2v }, which contains i itself iff v > 0.
        long long tot = (long long)(lower_bound(lo, hi, twov) - lower_bound(lo, hi, v));
        long long m = tot - (v > 0 ? 1LL : 0LL);
        long long ansB = C((long long)n - 1 - m, (long long)k - 1 - m);

        long long ans = (ansA + ansB) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
