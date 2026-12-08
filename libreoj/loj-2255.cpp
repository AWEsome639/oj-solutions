/*
 * LOJ #2255 "SNOI2017" Bomb (bomb chain reaction on a line)
 * ------------------------------------------------------------------
 * Problem (restated).  N bombs on a line, bomb i at X[i] with radius
 * R[i].  X is strictly increasing.  When bomb i explodes it detonates
 * every bomb j with X[i]-R[i] <= X[j] <= X[i]+R[i], recursively.
 * Output  sum_{i=1..N} i * (number of bombs detonated when bomb i is
 * the first one)  modulo 1e9+7.
 *
 * Key lemma 1 (interval shape).  The set S(i) of bombs detonated from
 * i is a contiguous range of indices.  Proof: bomb i detonates exactly
 * the bombs with index in [A[i],B[i]] (A/B from binary search, A[i] <=
 * i <= B[i]); the union of the detonation sets of the bombs in any
 * contiguous index range [l,r] is again contiguous, because consecutive
 * ranges overlap (bomb p's set contains p).  Induction on the number of
 * recursion rounds gives contiguity.
 *
 * Key lemma 2 (doubling).  Let S_k(i) be "bombs reachable from i using
 * at most 2^k detonation steps".  S_0(i) = [A[i],B[i]] (one step).
 * A path of length 2^(k+1) splits at its middle vertex, so
 *      S_{k+1}(i) = union over p in S_k(i) of S_k(p).
 * Every S_k(i) is one interval, hence
 *      L_{k+1}(i) = min_{p in S_k(i)} L_k(p),
 *      R_{k+1}(i) = max_{p in S_k(i)} R_k(p).
 * A shortest reachability path is simple, so it has at most N-1 steps;
 * as soon as 2^K >= N, S_K(i) is the full reachable set.  Also, if one
 * round changes nothing, the system is already a fixed point (the same
 * transition then reproduces the same arrays forever), so we may stop.
 *
 * Complexity: O(N log N) for the binary searches, then O(K * N)
 * with K = ceil(log2 N) <= 19 and O(1) range-min/max queries from a
 * sqrt-block structure rebuilt each round (block size 32).  Memory O(N).
 *
 * Values: |X| <= 1e18, 0 <= R <= 2e18, so X-R and X+R need 64-bit
 * signed integers (min -3e18, far from the -9.2e18 limit).
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 500005;
static const int BSHIFT = 5;
static const int BS = 1 << BSHIFT;
static const int MAXB = MAXN / BS + 4;

static int n;
static long long X[MAXN], Rad[MAXN];
static int A[MAXN], B[MAXN];

static int curL[MAXN], curR[MAXN];
static int nxtL[MAXN], nxtR[MAXN];

/* sqrt-block RMQ over curL (min) and curR (max), rebuilt every round */
static int prefMin[MAXN], sufMin[MAXN];
static int prefMax[MAXN], sufMax[MAXN];
static int blkMin[MAXB], blkMax[MAXB];
static int stMin[16][MAXB], stMax[16][MAXB];
static int lg2[MAXB];
static int nb;

static char ibuf[1 << 25];
static int ipos = 0, ilen = 0;

static inline long long readLL() {
    while (ipos < ilen && (ibuf[ipos] < '-' || ibuf[ipos] > '9')) ++ipos;
    int sgn = 1;
    if (ipos < ilen && ibuf[ipos] == '-') { sgn = -1; ++ipos; }
    long long x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x * sgn;
}

static void buildRMQ() {
    nb = (n + BS - 1) >> BSHIFT;
    for (int blk = 0; blk < nb; ++blk) {
        int l = blk << BSHIFT;
        int r = l + BS - 1;
        if (r >= n) r = n - 1;
        int mn = 2147483647, mx = -2147483647;
        for (int i = l; i <= r; ++i) {
            int v = curL[i]; if (v < mn) mn = v;
            int w = curR[i]; if (w > mx) mx = w;
        }
        blkMin[blk] = mn; blkMax[blk] = mx;
        mn = 2147483647; mx = -2147483647;
        for (int i = l; i <= r; ++i) {
            int v = curL[i]; if (v < mn) mn = v;
            int w = curR[i]; if (w > mx) mx = w;
            prefMin[i] = mn; prefMax[i] = mx;
        }
        mn = 2147483647; mx = -2147483647;
        for (int i = r; i >= l; --i) {
            int v = curL[i]; if (v < mn) mn = v;
            int w = curR[i]; if (w > mx) mx = w;
            sufMin[i] = mn; sufMax[i] = mx;
        }
    }
    for (int j = 0; j < nb; ++j) { stMin[0][j] = blkMin[j]; stMax[0][j] = blkMax[j]; }
    int lim = 1;
    while ((1 << lim) <= nb) ++lim;   /* lim <= 15 because nb <= MAXB */
    for (int k = 1; k < lim; ++k) {
        int half = 1 << (k - 1);
        for (int j = 0; j + (1 << k) <= nb; ++j) {
            int a = stMin[k - 1][j], b = stMin[k - 1][j + half];
            stMin[k][j] = a < b ? a : b;
            int c = stMax[k - 1][j], d = stMax[k - 1][j + half];
            stMax[k][j] = c > d ? c : d;
        }
    }
    lg2[1] = 0;
    for (int j = 2; j <= nb; ++j) lg2[j] = lg2[j >> 1] + 1;
}

static inline int qmin(int l, int r) {
    int bl = l >> BSHIFT, br = r >> BSHIFT;
    if (bl == br) {
        int mn = curL[l];
        for (int i = l + 1; i <= r; ++i) if (curL[i] < mn) mn = curL[i];
        return mn;
    }
    int res = sufMin[l] < prefMin[r] ? sufMin[l] : prefMin[r];
    int lo = bl + 1, hi = br - 1;
    if (lo <= hi) {
        int k = lg2[hi - lo + 1];
        int v = stMin[k][lo];
        int w = stMin[k][hi - (1 << k) + 1];
        if (w < v) v = w;
        if (v < res) res = v;
    }
    return res;
}

static inline int qmax(int l, int r) {
    int bl = l >> BSHIFT, br = r >> BSHIFT;
    if (bl == br) {
        int mx = curR[l];
        for (int i = l + 1; i <= r; ++i) if (curR[i] > mx) mx = curR[i];
        return mx;
    }
    int res = sufMax[l] > prefMax[r] ? sufMax[l] : prefMax[r];
    int lo = bl + 1, hi = br - 1;
    if (lo <= hi) {
        int k = lg2[hi - lo + 1];
        int v = stMax[k][lo];
        int w = stMax[k][hi - (1 << k) + 1];
        if (w > v) v = w;
        if (v > res) res = v;
    }
    return res;
}

int main() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
    n = (int)readLL();
    for (int i = 0; i < n; ++i) { X[i] = readLL(); Rad[i] = readLL(); }

    /* direct detonation range [A[i],B[i]] (indices are 0-based) */
    for (int i = 0; i < n; ++i) {
        long long lo = X[i] - Rad[i];
        long long hi = X[i] + Rad[i];
        A[i] = (int)(lower_bound(X, X + n, lo) - X);
        B[i] = (int)(upper_bound(X, X + n, hi) - X) - 1;
    }

    for (int i = 0; i < n; ++i) { curL[i] = A[i]; curR[i] = B[i]; }

    int K = 0;
    while ((1LL << K) < (long long)n) ++K;

    for (int lvl = 0; lvl < K; ++lvl) {
        buildRMQ();
        int changed = 0;
        for (int i = 0; i < n; ++i) {
            int l = curL[i], r = curR[i];
            int nl = qmin(l, r);
            int nr = qmax(l, r);
            nxtL[i] = nl; nxtR[i] = nr;
            if (nl != l || nr != r) changed = 1;
        }
        memcpy(curL, nxtL, sizeof(int) * (size_t)n);
        memcpy(curR, nxtR, sizeof(int) * (size_t)n);
        if (!changed) break;
    }

    const long long MOD = 1000000007LL;
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        long long cnt = (long long)curR[i] - curL[i] + 1;
        ans = (ans + ((long long)(i + 1) % MOD) * (cnt % MOD)) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
