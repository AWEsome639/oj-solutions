/*
  LOJ #3083  GXOI / GZOI2019

  Problem (restated)
  ------------------
  Given an n*n matrix of non-negative integers (n <= 1000, entries <= 2^31-1),
  output modulo 1e9+7:
    (1) the sum, over all sub-matrices, of the bitwise AND of their entries;
    (2) the sum, over all sub-matrices, of the bitwise OR  of their entries.

  Model and proof
  ---------------
  Step 1 (bit decomposition).  For a sub-matrix M and a bit b,
      bit b of AND(M) is 1  <=>  every cell of M has bit b set,
      bit b of OR(M)  is 1  <=>  at least one cell of M has bit b set.
  AND / OR act independently on every bit and the values are non-negative, so
      sum_M AND(M) = sum_b 2^b * #{M : every cell of M has bit b set}
      sum_M OR(M)  = sum_b 2^b * #{M : some  cell of M has bit b set}.
  Therefore it is enough to solve, for one fixed bit, the following two
  counting problems on the binary matrix B[i][j] = bit b of a[i][j]:
      c1 = #{sub-matrices all of whose cells are 1},
      c0 = #{sub-matrices all of whose cells are 0},
  because #{OR-bit = 1} = T - c0 with T = total number of sub-matrices
  = (n(n+1)/2)^2.  Note c1 = #{AND-bit = 1}.  No clamping and no modular
  inverse is used anywhere (1e9+7 is prime but we never need division).

  Step 2 (counting all-1 sub-matrices in O(n^2)).  For a fixed bottom row i let
      h[j] = number of consecutive 1-cells ending at (i,j) in column j
  (h[j] = 0 if B[i][j] = 0).  Every sub-matrix has a unique bottom row, so
      c1 = sum_i (number of all-1 sub-matrices whose bottom row is i).
  For a fixed i, an all-1 sub-matrix is a rectangle [l..r] x [i-H+1..i] with
  1 <= H <= min(h[l..r]).  Count it by its rightmost column j attaining the
  minimum height H over [l..r].  Then necessarily
      H = h[j],   l in [L[j] .. j],   r in [j .. R[j]],
  where L[j] = (last index < j with h < h[j]) + 1  (so h > h[j] is NOT
  required on the left: equal heights are allowed, the leftmost minimum is
  not the one we count) and R[j] = (next index > j with h <= h[j]) - 1 (so
  every column strictly right of j inside the window has h > h[j]).  Hence
      contribution(j) = h[j] * (j - L[j] + 1) * (R[j] - j + 1),
  and each rectangle is counted exactly once (at its rightmost minimum), so
  the sum over j is exact.  L[] and R[] are obtained with a monotonic stack
  in O(n) per row: L pops while h[top] >= h[j] (keeps a strictly smaller
  element), R pops while h[top] > h[j] (keeps a smaller-or-equal element).

  Step 3 (same routine twice).  c0 is the same count on the complemented
  matrix (replace bit b by 1-bit b), i.e. count all-1 sub-matrices with
  want = 0.  So per bit we run the O(n^2) sweep twice.

  Correctness of the sum over bits also needs the answer to be linear in the
  bits, which holds because AND / OR are bitwise: AND(M) = sum_b 2^b *
  [all cells have bit b].  Counts are at most T = (500500)^2 = 2.505e11 for
  n = 1000, so they fit in signed 64-bit; the final sums are taken modulo
  1e9+7.  Products inside the histogram contribution are at most
  1000*1000*1000 = 1e9 (fit in 64-bit, computed in long long anyway).

  Complexity
  ----------
  Time  O(32 * 2 * n^2)  (32 bit positions, 2 sweeps per position; n <= 1000
        => about 6.4e7 cell visits plus stack work), memory O(n^2) for the
        matrix and O(n) for the sweep.

  No shifting by a variable amount >= 32 is performed (bits 0..31 only), so
  there is no UB of the form `int >> b` with b >= 32 (rule 10).  The program
  uses standard input/output only (judgeInfo has no fileIo field).
*/

#include <cstdio>
#include <cstring>

static const int MAXN = 1000;
static const long long MOD = 1000000007LL;

static int n;
static unsigned int a[MAXN][MAXN];   /* entries are <= 2^31-1; unsigned keeps
                                        the `>>` well defined for bit 31 too */
static int h[MAXN];
static int stk[MAXN];
static int lb[MAXN], rb[MAXN];

/* Number of sub-matrices all of whose cells have bit b equal to `want`
   (want = 1: all cells have bit b set; want = 0: all cells have bit b clear).
   The exact count is at most (n(n+1)/2)^2 <= 2.505e11, which fits in long long. */
static long long countAll(int b, int want) {
    long long total = 0;
    std::memset(h, 0, sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) {
        const unsigned int *row = a[i];
        for (int j = 0; j < n; ++j) {
            int bit = (int)((row[j] >> b) & 1u);
            if (bit == want) ++h[j];
            else h[j] = 0;
        }
        int top = 0;
        for (int j = 0; j < n; ++j) {
            while (top > 0 && h[stk[top - 1]] >= h[j]) --top;
            lb[j] = (top > 0) ? stk[top - 1] + 1 : 0;
            stk[top++] = j;
        }
        top = 0;
        for (int j = n - 1; j >= 0; --j) {
            while (top > 0 && h[stk[top - 1]] > h[j]) --top;
            rb[j] = (top > 0) ? stk[top - 1] - 1 : n - 1;
            stk[top++] = j;
        }
        for (int j = 0; j < n; ++j) {
            total += (long long)h[j] * (long long)(j - lb[j] + 1)
                                       * (long long)(rb[j] - j + 1);
        }
    }
    return total;
}

int main() {
    if (std::scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::scanf("%u", &a[i][j]);
        }
    }

    long long T = (long long)n * (n + 1) / 2 % MOD;   /* #sub-matrices in one dim */
    T = T * T % MOD;                                  /* #sub-matrices total */

    long long andSum = 0, orSum = 0, p2 = 1;          /* p2 = 2^b mod MOD */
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
