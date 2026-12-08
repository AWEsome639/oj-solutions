// Luogu P2612 [ZJOI2012] Wave
//
// Input: N, M, K.  For a uniformly random permutation P of 1..N put
//     L = |P2-P1| + |P3-P2| + ... + |PN-P[N-1]|
// and print the probability P(L >= M) with exactly K digits after the point,
// rounded half up.
//
// Limits: 1 <= N <= 100, 1 <= K <= 30, 0 <= M < 2^31.  Tests with N = 100 have
// K <= 8, tests with K > 8 have N <= 50 (no single test has both N and K
// maximal).
//
// ---------------------------------------------------------------------------
// Algorithm (segment DP, values inserted in increasing order)
// ---------------------------------------------------------------------------
//
// Insert values 1,2,...,N one by one.  The already inserted values form some
// maximal runs ("blocks") inside the final permutation; two neighbouring blocks
// are always separated by at least one not yet filled position.  Additionally
// track p = how many of the two ends (position 1 and position N) already hold an
// inserted value.
//
// When value i is inserted, look at its two sides:
//   * side touches an end of the whole permutation -> contributes +i,
//   * side touches an inserted (smaller) value      -> contributes +i,
//   * side is still empty (a larger value will come) -> contributes -i.
// The total contribution of value i is the sum over its two sides, and summing
// over all i gives exactly L (each adjacent pair {a,b}, a<b, contributes (b-a),
// counted as +b from b's side and -a from a's side).
//
// Classify the insertion of i:
//   (1) both sides empty, i is not at an end      -> new block,  value -2i
//       ways: j+1-p   (j-1 inner gaps plus 2-p outer gaps)
//   (2) one side is an end, the other one empty   -> new block,  value -i
//       ways: 2-p     (the free ends among position 1 and position N)
//   (3) one side touches a block, the other empty -> same block, value  0
//       ways: 2j-p    (two sides per block, minus the p sides sitting on ends)
//   (4) both sides touch blocks                   -> merge,      value +2i
//       ways: j-1     (choose one of the j-1 inner gaps)
//   (5) one side is an end, the other one a block -> same block, value +i
//       ways: 2-p
// Every transition multiplies by its number of structural choices and divides by
// i.  After the last insertion the total mass is exactly N! / N! = 1 (the exact
// integer run below produces exactly N! permutations in total), so the DP state
// values are probabilities.
//
// Reachable states are only kept when the block count can still sink to 1 in the
// remaining steps, i.e. j <= N-i+1; a block count can drop by at most one per
// insertion, so this pruning never removes a state that can reach the answer
// (j=1, p=2 after all N insertions, with accumulated value >= M).
//
// Precision handling ("data splitting", as required by the limits):
//   * N <= 60: the DP is run on exact integers (counts, divided by N! only at the
//     very end and rounded half up once), so the printed digits are exact.  This
//     covers every test with K > 8, because the limits put those at N <= 50.
//   * N > 60 (then K <= 8): the DP is run in double.  Eight decimals need an
//     absolute error below 5e-9, while double delivers about 1e-15 here.
//
// Complexity: O(N^2 * W) states with W = range of the accumulated value
// (<= 5*N^2/8 ~ 5000 for N = 100), i.e. at most ~1.1e7 (i,j,value) states,
// well inside the limits.

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <climits>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

static int N, M, K;

// ---------------------------------------------------------------------------
// small helpers
// ---------------------------------------------------------------------------

static int maxWave(int n) {          // largest possible value of L
    if (n <= 1) return 0;
    return n * n / 2 - 1;
}

static void printZero() {
    putchar('0');
    if (K > 0) {
        putchar('.');
        for (int i = 0; i < K; ++i) putchar('0');
    }
    putchar('\n');
}

static void printOne() {
    putchar('1');
    if (K > 0) {
        putchar('.');
        for (int i = 0; i < K; ++i) putchar('0');
    }
    putchar('\n');
}

// ---------------------------------------------------------------------------
// value range of every (level, block count) state -- used to size/limit loops
// ---------------------------------------------------------------------------

struct Bounds {
    int n, jm;
    vector<int> lo, hi;      // indexed by level*(jm+1)+blocks
    int klo, khi;

    void init(int n_) {
        n = n_;
        jm = (n + 1) / 2;    // j <= min(i, n-i+1) <= (n+1)/2
        size_t sz = (size_t)(n + 1) * (jm + 1);
        lo.assign(sz, INT_MAX);
        hi.assign(sz, INT_MIN);
        lo[0] = 0; hi[0] = 0;
        for (int i = 1; i <= n; ++i) {
            int cap = n - i + 1;
            int *clo = &lo[(size_t)i * (jm + 1)];
            int *chi = &hi[(size_t)i * (jm + 1)];
            const int *plo = &lo[(size_t)(i - 1) * (jm + 1)];
            const int *phi = &hi[(size_t)(i - 1) * (jm + 1)];
            int v2 = 2 * i;
            for (int j = 0; j <= jm; ++j) {
                if (plo[j] > phi[j]) continue;
                int L = plo[j], H = phi[j];
                if (j + 1 <= cap && j + 1 <= jm) {           // (1) new block
                    clo[j + 1] = min(clo[j + 1], L - v2);
                    chi[j + 1] = max(chi[j + 1], H - v2);
                    clo[j + 1] = min(clo[j + 1], L - i);     // (2) new block at end
                    chi[j + 1] = max(chi[j + 1], H - i);
                }
                if (j >= 1 && j <= cap) {
                    clo[j] = min(clo[j], L);                 // (3) attach
                    chi[j] = max(chi[j], H);
                    clo[j] = min(clo[j], L + i);             // (5) attach at end
                    chi[j] = max(chi[j], H + i);
                }
                if (j >= 2 && j - 1 <= cap) {                // (4) merge
                    clo[j - 1] = min(clo[j - 1], L + v2);
                    chi[j - 1] = max(chi[j - 1], H + v2);
                }
            }
        }
        klo = INT_MAX; khi = INT_MIN;
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= jm; ++j) {
                size_t id = (size_t)i * (jm + 1) + j;
                if (lo[id] <= hi[id]) {
                    klo = min(klo, lo[id]);
                    khi = max(khi, hi[id]);
                }
            }
    }
};

// ---------------------------------------------------------------------------
// floating point variant (used when N > 60, which implies K <= 8)
// ---------------------------------------------------------------------------

// Print a probability in [0,1] with K decimals, rounding half up (the rule the
// statement asks for).  Digits are peeled off one by one, so the value is never
// scaled by 10^K as a whole (which would cost too much accuracy for K = 8).
static void printReal(double ans) {
    // The true value never exceeds 1; ans >= 1 can only be floating point noise
    // around a probability that is 1 up to more than 8 decimals, where printing
    // "1.000..." is the correctly rounded answer anyway.
    if (!(ans < 1.0)) {
        printOne();
        return;
    }
    if (K == 0) {
        printf("%.0f\n", ans + 0.5);
        return;
    }
    char dg[64];
    double f = ans;
    for (int i = 0; i < K; ++i) {
        f *= 10.0;
        int d = (int)f;
        if (d < 0) d = 0;
        if (d > 9) d = 9;
        dg[i] = (char)('0' + d);
        f -= (double)d;
    }
    if (f >= 0.5) {             // round half up on the last printed digit
        int i = K - 1;
        while (i >= 0 && dg[i] == '9') { dg[i] = '0'; --i; }
        if (i < 0) { printOne(); return; }
        ++dg[i];
    }
    putchar('0');
    putchar('.');
    fwrite(dg, 1, (size_t)K, stdout);
    putchar('\n');
}

static void solveReal() {
    Bounds b;
    b.init(N);
    int jm = b.jm, kc = b.khi - b.klo + 1;
    size_t layer = (size_t)(jm + 1) * 3 * (size_t)kc;
    vector<double> cur(layer, 0.0), nxt(layer, 0.0);

    cur[(size_t)(0 - b.klo)] = 1.0;              // state j=0, p=0, value 0

    for (int i = 1; i <= N; ++i) {
        fill(nxt.begin(), nxt.end(), 0.0);
        int cap = N - i + 1;
        for (int j = 0; j <= jm; ++j) {
            size_t id = (size_t)(i - 1) * (jm + 1) + j;
            if (b.lo[id] > b.hi[id]) continue;
            int l = b.lo[id], h = b.hi[id];
            int j1 = j + 1;
            bool okNew = (j1 <= cap && j1 <= jm);
            bool okAtt = (j >= 1 && j <= cap);
            bool okMrg = (j >= 2 && j - 1 <= cap);
            for (int p = 0; p < 3; ++p) {
                size_t src = ((size_t)j * 3 + p) * kc - b.klo;
                size_t tNew = okNew ? (((size_t)j1 * 3 + p) * kc - b.klo) : 0;
                size_t tAtt = okAtt ? (((size_t)j * 3 + p) * kc - b.klo) : 0;
                size_t tMrg = okMrg ? (((size_t)(j - 1) * 3 + p) * kc - b.klo) : 0;
                size_t tNewEnd = (okNew && p < 2) ? (((size_t)j1 * 3 + (p + 1)) * kc - b.klo) : 0;
                size_t tAttEnd = (okAtt && p < 2) ? (((size_t)j * 3 + (p + 1)) * kc - b.klo) : 0;
                int wNew = j + 1 - p, wAtt = 2 * j - p, wMrg = j - 1, wEnd = 2 - p;
                double inv = 1.0 / (double)i;
                for (int k = l; k <= h; ++k) {
                    double v = cur[src + k];
                    if (v == 0.0) continue;
                    if (okNew) {
                        nxt[tNew + (k - 2 * i)] += v * wNew * inv;
                        if (p < 2) nxt[tNewEnd + (k - i)] += v * wEnd * inv;
                    }
                    if (okAtt) {
                        nxt[tAtt + k] += v * wAtt * inv;
                        if (p < 2) nxt[tAttEnd + (k + i)] += v * wEnd * inv;
                    }
                    if (okMrg) nxt[tMrg + (k + 2 * i)] += v * wMrg * inv;
                }
            }
        }
        cur.swap(nxt);
    }

    double ans = 0.0;
    size_t id = (size_t)N * (jm + 1) + 1;
    int l = max(M, b.lo[id]), h = b.hi[id];
    size_t base = ((size_t)1 * 3 + 2) * kc - b.klo;
    for (int k = l; k <= h; ++k) ans += cur[base + k];

    printReal(ans);
}

// ---------------------------------------------------------------------------
// exact big integer variant (used when N <= 60)
// ---------------------------------------------------------------------------

typedef unsigned int u32;
typedef unsigned long long u64;

static const u32 BASE = 1000000000u;   // 1e9 per limb
// 126 decimal digits.  For N <= 60 the largest intermediate DP weight is about
// 83 digits and the final scaling needs at most 82 + K <= 112 digits, so this is
// ample (the exact run is never used above N = 60, see main).
static const int LEN = 14;

struct BN {
    u32 d[LEN];
    BN() { memset(d, 0, sizeof(d)); }
    void setOne() { memset(d, 0, sizeof(d)); d[0] = 1; }
};

static void bnAddMul(BN &a, const BN &b, int mult) {   // a += b*mult
    u64 carry = 0;
    for (int i = 0; i < LEN; ++i) {
        u64 cur = (u64)a.d[i] + (u64)b.d[i] * (u64)mult + carry;
        a.d[i] = (u32)(cur % BASE);
        carry = cur / BASE;
    }
}

static void bnMulSmall(BN &a, int mult) {
    u64 carry = 0;
    for (int i = 0; i < LEN; ++i) {
        u64 cur = (u64)a.d[i] * (u64)mult + carry;
        a.d[i] = (u32)(cur % BASE);
        carry = cur / BASE;
    }
}

static int bnCmp(const BN &a, const BN &b) {
    for (int i = LEN - 1; i >= 0; --i)
        if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
    return 0;
}

static void bnSub(BN &a, const BN &b) {                // a -= b, a >= b
    long long borrow = 0;
    for (int i = 0; i < LEN; ++i) {
        long long cur = (long long)a.d[i] - (long long)b.d[i] - borrow;
        borrow = 0;
        if (cur < 0) { cur += (long long)BASE; borrow = 1; }
        a.d[i] = (u32)cur;
    }
}

static void bnDivMod(const BN &a, const BN &b, BN &q, BN &r) {
    q = BN(); r = BN();
    for (int i = LEN - 1; i >= 0; --i) {
        for (int t = LEN - 1; t >= 1; --t) r.d[t] = r.d[t - 1];   // r *= BASE
        r.d[0] = a.d[i];
        u32 blo = 0, bhi = BASE - 1, best = 0;
        while (blo <= bhi) {
            u32 mid = blo + (bhi - blo) / 2;
            BN t = b;
            bnMulSmall(t, (int)mid);
            if (bnCmp(t, r) <= 0) {
                best = mid;
                if (mid == BASE - 1) break;
                blo = mid + 1;
            } else {
                if (mid == 0) break;
                bhi = mid - 1;
            }
        }
        q.d[i] = best;
        if (best) {
            BN t = b;
            bnMulSmall(t, (int)best);
            bnSub(r, t);
        }
    }
}

static string bnToString(const BN &a) {
    int hi = LEN - 1;
    while (hi > 0 && a.d[hi] == 0) --hi;
    char buf[32];
    string s;
    snprintf(buf, sizeof(buf), "%u", a.d[hi]);
    s = buf;
    for (int i = hi - 1; i >= 0; --i) {
        snprintf(buf, sizeof(buf), "%09u", a.d[i]);
        s += buf;
    }
    return s;
}

static void solveExact() {
    Bounds b;
    b.init(N);
    int jm = b.jm, kc = b.khi - b.klo + 1;
    size_t layer = (size_t)(jm + 1) * 3 * (size_t)kc;
    vector<BN> cur(layer), nxt(layer);

    cur[(size_t)0 * 3 * kc + (0 - b.klo)].d[0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (size_t t = 0; t < layer; ++t) nxt[t] = BN();
        int cap = N - i + 1;
        for (int j = 0; j <= jm; ++j) {
            size_t id = (size_t)(i - 1) * (jm + 1) + j;
            if (b.lo[id] > b.hi[id]) continue;
            int l = b.lo[id], h = b.hi[id];
            int j1 = j + 1;
            bool okNew = (j1 <= cap && j1 <= jm);
            bool okAtt = (j >= 1 && j <= cap);
            bool okMrg = (j >= 2 && j - 1 <= cap);
            for (int p = 0; p < 3; ++p) {
                size_t src = ((size_t)j * 3 + p) * kc - b.klo;
                size_t tNew = okNew ? (((size_t)j1 * 3 + p) * kc - b.klo) : 0;
                size_t tAtt = okAtt ? (((size_t)j * 3 + p) * kc - b.klo) : 0;
                size_t tMrg = okMrg ? (((size_t)(j - 1) * 3 + p) * kc - b.klo) : 0;
                size_t tNewEnd = (okNew && p < 2) ? (((size_t)j1 * 3 + (p + 1)) * kc - b.klo) : 0;
                size_t tAttEnd = (okAtt && p < 2) ? (((size_t)j * 3 + (p + 1)) * kc - b.klo) : 0;
                int wNew = j + 1 - p, wAtt = 2 * j - p, wMrg = j - 1, wEnd = 2 - p;
                for (int k = l; k <= h; ++k) {
                    const BN &v = cur[src + k];
                    bool zero = true;
                    for (int t = 0; t < LEN; ++t)
                        if (v.d[t]) { zero = false; break; }
                    if (zero) continue;
                    if (okNew) {
                        bnAddMul(nxt[tNew + (k - 2 * i)], v, wNew);
                        if (p < 2) bnAddMul(nxt[tNewEnd + (k - i)], v, wEnd);
                    }
                    if (okAtt) {
                        bnAddMul(nxt[tAtt + k], v, wAtt);
                        if (p < 2) bnAddMul(nxt[tAttEnd + (k + i)], v, wEnd);
                    }
                    if (okMrg) bnAddMul(nxt[tMrg + (k + 2 * i)], v, wMrg);
                }
            }
        }
        cur.swap(nxt);
    }

    // exact number of permutations with L >= M
    BN total;
    {
        size_t id = (size_t)N * (jm + 1) + 1;
        int l = max(M, b.lo[id]), h = b.hi[id];
        size_t base = ((size_t)1 * 3 + 2) * kc - b.klo;
        for (int k = l; k <= h; ++k) bnAddMul(total, cur[base + k], 1);
    }

    // N! as an exact big integer
    BN fact;
    fact.setOne();
    for (int i = 2; i <= N; ++i) bnMulSmall(fact, i);

    // answer = round(total * 10^K / N!), half up
    BN a = total;
    for (int i = 0; i < K; ++i) bnMulSmall(a, 10);
    BN q, r;
    bnDivMod(a, fact, q, r);
    BN twice = r;
    bnMulSmall(twice, 2);
    if (bnCmp(twice, fact) >= 0) {
        BN one;
        one.setOne();
        bnAddMul(q, one, 1);
    }

    string s = bnToString(q);
    if (K == 0) {
        printf("%s\n", s.c_str());
        return;
    }
    if ((int)s.size() > K) {
        int ip = (int)s.size() - K;
        printf("%s.%s\n", s.substr(0, ip).c_str(), s.substr(ip).c_str());
    } else {
        printf("0.");
        for (int i = (int)s.size(); i < K; ++i) putchar('0');
        printf("%s\n", s.c_str());
    }
}

// ---------------------------------------------------------------------------

int main() {
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;

    if (N <= 1) {
        if (M <= 0) printOne(); else printZero();
        return 0;
    }
    if (M > maxWave(N)) {
        printZero();
        return 0;
    }
    // Exact arithmetic is affordable up to N = 60; the constraints put every
    // K > 8 test at N <= 50, so all high precision answers are exact.  Only
    // N > 60 (and then necessarily K <= 8) runs in double.
    if (N <= 60) solveExact();
    else solveReal();
    return 0;
}
