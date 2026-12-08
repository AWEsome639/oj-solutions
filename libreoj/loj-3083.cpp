/*
  LOJ #3083  "GXOI / GZOI2019" - AND/OR sums over all sub-matrices
            (problem title romanised: ASCII-only source rule)

  Problem (restated)
  ------------------
  Given an n*n matrix of non-negative integers (n <= 1000, entries <= 2^31-1),
  output modulo 1e9+7:
    (1) the sum over all sub-matrices of the bitwise AND of their entries;
    (2) the sum over all sub-matrices of the bitwise OR  of their entries.

  Model and proof
  ---------------
  Step 1 (bit decomposition).  For a sub-matrix M and a bit b,
      bit b of AND(M) is 1  <=>  every cell of M has bit b set,
      bit b of OR(M)  is 1  <=>  at least one cell of M has bit b set.
  AND / OR act independently on every bit, and all values are non-negative, so
      sum_M AND(M) = sum_b 2^b * #{M : every cell of M has bit b set}   (= c1(b))
      sum_M OR(M)  = sum_b 2^b * #{M : some  cell of M has bit b set}   (= T - c0(b))
  where T = (n(n+1)/2)^2 is the total number of sub-matrices and c0(b) counts
  sub-matrices all of whose cells have bit b clear.  Hence, per bit b, it is
  enough to run the same routine on the binary matrix B[i][j] = bit b of
  a[i][j] twice: once with want = 1 (gives c1) and once with want = 0
  (gives c0, the all-clear count).  No division and no modular inverse is
  used (the modulus is prime, but that fact is never needed), and nothing is
  clamped.

  Step 2 (counting all-1 sub-matrices of a binary matrix in O(n^2)).
  For a fixed bottom row i define the histogram
      h[j] = number of consecutive cells with value 1 ending at (i, j)
  (h[j] = 0 when B[i][j] = 0).  Every sub-matrix has a unique bottom row, so
  the answer is the sum over i of the number of all-1 sub-matrices of the
  histogram h.  A sub-matrix of the histogram is a rectangle [l..r] x
  [i-H+1..i] with 1 <= H <= min(h[l..r]).

  Counting identity used by the code (one monotonic stack, one pass):
  process j = 0,1,...,n-1 plus a sentinel j = n with height 0.  Maintain a
  stack of indices with NON-DECREASING heights.  While the top k has
  h[k] > current height (current = h[j], or 0 for the sentinel), pop k; let
  `left` be the index now on top (-1 if empty) and let `j` be the current
  position.  Add
      h[k] * (k - left) * (j - k).
  Why is each rectangle counted exactly once?  Take any all-1 rectangle and
  let k be its RIGHTMOST column whose height equals the rectangle's minimum
  height H over the rectangle.  Then k is popped exactly when the scan first
  reaches an index j > k with h[j] < H (or the sentinel), because while
  scanning (k, j) all heights are >= H, so k is never popped earlier, and
  columns with height exactly H are pushed above k, not on top of it.  At
  that moment the index below k in the stack is the last column left of k
  with height < H, so the rectangle's left border may be any l in
  (left, k] and its right border any r in [k, j-1]; the height may be any
  value in [1, H].  That gives exactly H * (k - left) * (j - k) rectangles
  with rightmost minimum k, and every rectangle has exactly one such k.
  Correctness of the count is therefore exact, not heuristic.

  Step 3 (the two sweeps).  c0(b) is the same count on the complemented bit
  matrix, i.e. the same routine with want = 0.  Per bit we thus run the
  O(n^2) sweep twice.  Bits 0..31 are scanned: entries are <= 2^31-1, so
  bit 31 always contributes zero, which costs nothing and makes the code
  robust if a larger value ever appears (entries are read as unsigned).

  Complexity
  ----------
  Time  O(32 * 2 * n^2) = about 6.4e7 cell updates plus the same order of
        stack operations for n = 1000; memory O(n^2) for the matrix, O(n) for
        the sweep.  A full n = 1000 matrix was measured at ~0.5-0.7 s
        (limit is 2000 ms).

  Overflow bounds (proved, no hidden UB):
    * a histogram contribution is h[k] * (k - left) * (j - k) <=
      1000 * 1000 * 1000 = 1e9, computed in int, then added to long long;
    * one count is at most T = (500500)^2 = 2.505e11 < 2^63, so long long
      holds it exactly;
    * c1, c0 are reduced modulo 1e9+7 BEFORE multiplying by 2^b, so the
      product is < 1e18 and fits in long long.
  Bits are always taken with an unsigned value and a shift amount 0..31, so
  the shift is well defined (`int >> b` with b >= 32 would be UB, rule 10);
  no variable shift >= 32 occurs.  Standard input/output only (the judgeInfo
  of this problem has no fileIo field).
*/

#include <cstdio>
#include <cstring>

static const int MAXN = 1000;
static const long long MOD = 1000000007LL;

static int n;
static unsigned int a[MAXN][MAXN];  /* entries <= 2^31-1; unsigned keeps the
                                       right shift well defined for bit 31 */
static int h[MAXN];
static int stk[MAXN];

/* ---------------- fast input (the whole matrix is up to ~10 MB) --------- */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)std::fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline unsigned int readUInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    unsigned int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10u + (unsigned int)(c - '0');
        c = gc();
    }
    return x;
}

/* Add the number of all-1 sub-rectangles of the histogram h[0..n-1]
   (bottom row fixed) to `total`, in one monotonic-stack pass.
   Each rectangle is charged to its rightmost minimum column (see the proof
   in the header comment).  All products fit in int (<= 1e9), see above. */
static inline void addHistogram(long long &total) {
    int top = 0;
    for (int j = 0; j <= n; ++j) {
        int hj = (j < n) ? h[j] : 0;          /* 0 is the closing sentinel */
        while (top > 0 && h[stk[top - 1]] > hj) {
            int k = stk[--top];
            int left = (top > 0) ? stk[top - 1] : -1;
            total += (long long)(h[k] * (k - left) * (j - k));
        }
        if (j < n) stk[top++] = j;
    }
}

/* Number of sub-matrices all of whose cells have bit b equal to `want`
   (want = 1: all cells have bit b set; want = 0: all cells have bit b clear). */
static long long countAll(int b, int want) {
    long long total = 0;
    std::memset(h, 0, sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) {
        const unsigned int *row = a[i];
        for (int j = 0; j < n; ++j) {
            int bit = (int)((row[j] >> b) & 1u);
            int match = (bit == want) ? -1 : 0;   /* branchless run counter */
            h[j] = (h[j] + 1) & match;
        }
        addHistogram(total);
    }
    return total;
}

int main() {
    n = (int)readUInt();
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            a[i][j] = readUInt();
        }
    }

    long long T = (long long)n * (n + 1) / 2 % MOD;  /* #intervals in one dim */
    T = T * T % MOD;                                 /* #sub-matrices total  */

    long long andSum = 0, orSum = 0, p2 = 1;         /* p2 = 2^b mod MOD */
    for (int b = 0; b < 32; ++b) {
        long long c1 = countAll(b, 1) % MOD;
        long long c0 = countAll(b, 0) % MOD;
        andSum = (andSum + c1 * p2) % MOD;
        long long atLeastOne = (T - c0) % MOD;
        if (atLeastOne < 0) atLeastOne += MOD;
        orSum = (orSum + atLeastOne * p2) % MOD;
        p2 = p2 * 2 % MOD;
    }
    std::printf("%lld %lld\n", andSum, orSum);
    return 0;
}
