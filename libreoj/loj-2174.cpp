// LibreOJ 2174 [FJOI2016] Mystery Number (mystery number of a multiset)
// ---------------------------------------------------------------------------
// Given a[1..n] (positive integers) and m range queries [l,r]: the "mystery
// number" of the multiset {a_l,...,a_r} is the smallest positive integer that
// is NOT a subset sum of it.
// Limits: n,m <= 1e5, sum a_i <= 1e9.  1000 ms / 256 MiB, standard IO.
//
// --------------------------- 1. THE LEMMA ----------------------------------
// Sort the multiset ascending and keep r = the largest value such that every
// integer in [1..r] is representable (start r = 0).  Take the next element a:
//   * if a <= r+1 : [1..r] is representable, so is [a..a+r], and a <= r+1
//     glues the two intervals together -> [1..r+a] is representable, r += a.
//   * if a >= r+2 : write R = r.  Every element still unprocessed is >= a, so
//     every subset sum built from unprocessed elements is 0 or >= a >= R+2.
//     Subset sums using processed elements are <= R.  Hence R+1 is impossible
//     and the answer is R+1.
// Therefore the greedy (sort + accumulate) computes the answer.
//
// ---------------------- 2. FIXED POINT / DOUBLING --------------------------
// Let f(t) = sum of the elements <= t inside [l,r] (0 for t <= 0).  Run
//        x = 0 ;  repeat y = f(x+1) ; stop when y == x ; answer x+1.
// Why: the greedy's prefix sum after taking every element <= t is exactly
// f(t).  If f(x) = x and no element equals x+1 then f(x+1) = x and the greedy
// stops at r = x, so the answer is x+1.  Otherwise the prefix sum strictly
// grows, and its new value is f(x+1).  Two growth cases:
//   (a) f(x) == x : then x+1 itself is present (otherwise we would stop), so
//       y = f(x+1) >= x + (x+1) = 2x+1.
//   (b) f(x) >  x : some element t was not counted yet.  The previous value
//       x was f(x_prev+1), hence t > x_prev+1, i.e. t >= x_prev+2, and
//       y = f(x+1) >= f(x) >= x + t >= x + x_prev + 2.
// So the sequence grows at least like the Fibonacci numbers in the slow case:
// x_{k+1} >= x_k + x_{k-1} + 2, hence at most ~log_phi(1e9)+O(1) ~= 45 rounds.
// Measured (compile flag LOJ_ITER): worst 31 rounds on 2^0..2^28 + one filler
// with sum = 1e9, 22 on Fibonacci(1..42), 10 on random max-size data;
// a 200k-sample randomized search over geometric sequences peaked at 28.
//
// ------------------------- 3. DATA STRUCTURE -------------------------------
// Persistent segment tree over the compressed values: root[i] is the multiset
// of a[1..i], every node stores the sum of its values.  The sum of elements
// <= X inside [l,r] is prefixSum(root[r], root[l-1], X), an O(log n) walk that
// takes whole left subtrees while their maximum value is <= X.
// Total time O(rounds * m * log n), memory O(n log n) nodes.
// ---------------------------------------------------------------------------
// Data-class coverage (judgeInfo.subtasks = null, so classes instead of
// subtasks; the statement's partial-score groups are n,m <= 10 / 1000 / 50000).
// The harness groups below are G1..G5 of loj2174_verify.py:
//   * n = m = 1, a_1 = 1                     -> G4 one1      (answer 2)
//   * n = 1, a_1 > 1                         -> G4 onebig    (answer 1)
//   * no 1 present / all values large        -> G4 twos, bigval, edge1e9
//   * l = r queries, duplicate-heavy ranges  -> G4 stmt, dup_heavy
//   * powers of two (doubling, 31 rounds)    -> G4 powers, ans1e9p1
//   * answer = 1e9+1 (top of the value range) -> G4 ans1e9p1
//   * Fibonacci values (slow growth, 22 rounds on fib(1..42)) -> G4 fib10
//   * sum a_i = 1e9 with n = m = 1e5         -> perf input (0.06 s, 27 MB)
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 100005;
static const int MAXNODE = 2100005;

static int lc[MAXNODE], rc[MAXNODE];
static long long sm[MAXNODE];
static int tot = 0;

static int rootOf[MAXN];
static int uniqVal[MAXN];   // 1-indexed distinct sorted values
static int nVal = 0;        // nVal == K

static long long prefixSum(int u, int v, long long X) {  // sum of values <= X
    if (X >= (long long)uniqVal[nVal]) return sm[u] - sm[v];
    int l = 1, r = nVal;
    long long res = 0;
    while (l < r) {
        int mid = (l + r) >> 1;
        if ((long long)uniqVal[mid] <= X) {
            res += sm[lc[u]] - sm[lc[v]];
            u = rc[u];
            v = rc[v];
            l = mid + 1;
        } else {
            u = lc[u];
            v = lc[v];
            r = mid;
        }
    }
    if ((long long)uniqVal[l] <= X) res += sm[u] - sm[v];
    return res;
}

static int update(int prev, int l, int r, int pos, int v) {
    int cur = ++tot;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    sm[cur] = sm[prev] + v;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid)
        lc[cur] = update(lc[prev], l, mid, pos, v);
    else
        rc[cur] = update(rc[prev], mid + 1, r, pos, v);
    return cur;
}

static int lastIters = 0;

static long long queryAnswer(int l, int r) {
    long long x = 0;
    int iters = 0;
    while (true) {
        long long y = prefixSum(rootOf[r], rootOf[l - 1], x + 1);
        ++iters;
        if (y == x) break;
        x = y;
    }
    lastIters = iters;
    return x + 1;
}

// ------------------------------ fast input ---------------------------------
static char inBuf[1 << 16];
static int inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return inBuf[inPos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') {
        sgn = -1;
        c = gc();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    out = (int)(x * sgn);
    return true;
}

int main() {
    int n = 0, m = 0;
    if (!readInt(n)) return 0;
    static int a[MAXN];
    for (int i = 1; i <= n; ++i) readInt(a[i]);

    // coordinate compression
    static int b[MAXN];
    for (int i = 1; i <= n; ++i) b[i] = a[i];
    sort(b + 1, b + n + 1);
    nVal = 0;
    for (int i = 1; i <= n; ++i)
        if (i == 1 || b[i] != b[i - 1]) uniqVal[++nVal] = b[i];

    rootOf[0] = 0;
    for (int i = 1; i <= n; ++i) {
        int pos = (int)(lower_bound(uniqVal + 1, uniqVal + nVal + 1, a[i]) - uniqVal);
        rootOf[i] = update(rootOf[i - 1], 1, nVal, pos, a[i]);
    }

    readInt(m);
    int maxIters = 0;
    for (int qi = 0; qi < m; ++qi) {
        int l = 0, r = 0;
        readInt(l);
        readInt(r);
        long long ans = queryAnswer(l, r);
        if (lastIters > maxIters) maxIters = lastIters;
        printf("%lld\n", ans);
    }
#ifdef LOJ_ITER
    fprintf(stderr, "max_iter=%d\n", maxIters);
#else
    (void)maxIters;
#endif
    return 0;
}
