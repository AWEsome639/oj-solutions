// LOJ 2248  "NOI2014" Random Number Generator
// ---------------------------------------------------------------------------
// Problem.  A permutation T[1..K] (K = N*M) is produced from
//     x_i = (a*x_{i-1}^2 + b*x_{i-1} + c) mod d,   i = 1..K,
// by starting with T[i] = i and, for i = 1..K, swapping T[i] with
// T[(x_i mod i) + 1]; then Q extra swaps (u_i, v_i) are applied.
// The values are laid out row by row: cell (i,j) holds T[(i-1)*M + j].
// A monotone path from (1,1) to (N,M) (only right / down moves) visits
// N+M-1 cells; sorting their values gives a "path sequence".  Output the
// lexicographically smallest possible path sequence.
//
// Algorithm.
//   * Build T, then pos[v] = 1-based index of the cell holding value v.
//   * Scan values v = 1,2,...,K in increasing order and keep the set S of
//     values accepted so far (S is always a chain in the product order).
//     For every row i maintain
//         L[i] = max{ column of a cell of S in a row < i }   (1 if none)
//         R[i] = min{ column of a cell of S in a row > i }   (M if none)
//     Then a cell (i,j) can be added to S iff L[i] <= j <= R[i]:
//       - a cell above row i must not be to the right of it,
//       - a cell below row i must not be to the left of it,
//       - cells in the very same row are always comparable.
//     If the test passes, accept v, then
//         for r < i: R[r] = min(R[r], j)      (new cell lies below row r)
//         for r > i: L[r] = max(L[r], j)      (new cell lies above row r)
//     Row i itself needs no update: same-row cells stay comparable.
//   * Print the accepted values in the scanning order (which is sorted).
//
// Correctness sketch (full proof in loj2248_statement.md).
//   (1) By induction the arrays L,R describe exactly the cells comparable
//       with every element of S; hence the feasibility test is exact and S
//       stays a chain.
//   (2) A maximal chain of the grid poset starts at (1,1), ends at (N,M),
//       and two consecutive elements differ by one step: if
//       (i,j) < (i',j') with (i,j) != (i',j') then either i < i' (then
//       (i+1,j) lies strictly between) or j < j' (then (i,j+1) does).
//       So the final S is exactly a monotone path with N+M-1 cells.
//   (3) Let S be the accepted prefix and v the smallest still-unprocessed
//       value whose cell is feasible with S.  A path through S + (v's cell)
//       exists, so some path sequence has next element v.  If a value
//       u < v could be the next element of a path sequence whose previous
//       elements are S, then u was rejected earlier against a subset of S;
//       a superset cannot restore comparability, contradiction.  Therefore
//       the next element is forced to be v, which is exactly the greedy
//       choice; induction gives lexicographic minimality.
//
// Complexity.  O(K + Q + (N+M)*N) time, O(K + N) memory.
//   K = N*M <= 25,000,000; the boundary updates perform at most
//   (N+M-1)*N <= 10,000*5,000 = 5*10^7 operations.
//   Memory: two int arrays of K+1 entries appear only while the inverse
//   permutation is built (2*25e6*4 bytes = 190.7 MiB < 256 MiB limit);
//   T is released before the greedy scan, which then uses 1 array.
//
// Input / output are standard (judgeInfo has no fileIo, checker = lines).
// Pure ASCII, C++14.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>

int main() {
    long long x0, a, b, c, d;
    if (std::scanf("%lld %lld %lld %lld %lld", &x0, &a, &b, &c, &d) != 5) return 0;
    int N, M, Q;
    if (std::scanf("%d %d %d", &N, &M, &Q) != 3) return 0;

    const int K = N * M;                       /* <= 25,000,000, fits int */
    int *T = (int *)std::malloc(sizeof(int) * (size_t)(K + 1));
    if (!T) return 0;
    for (int i = 1; i <= K; ++i) T[i] = i;

    /* x_i = (a*x_{i-1}^2 + b*x_{i-1} + c) mod d; a*x^2 <= 3e18 < 2^63. */
    const unsigned long long ua = (unsigned long long)a;
    const unsigned long long ub = (unsigned long long)b;
    const unsigned long long uc = (unsigned long long)c;
    const unsigned long long ud = (unsigned long long)d;
    unsigned long long x = (unsigned long long)x0;
    for (int i = 1; i <= K; ++i) {
        x = (ua * x * x + ub * x + uc) % ud;
        const int j = (int)(x % (unsigned long long)i) + 1;
        const int t = T[i];
        T[i] = T[j];
        T[j] = t;
    }
    for (int q = 0; q < Q; ++q) {
        int u, v;
        if (std::scanf("%d %d", &u, &v) != 2) return 0;
        if (u != v) {
            const int t = T[u];
            T[u] = T[v];
            T[v] = t;
        }
    }

    /* Inverse permutation: pos[value] = index in T (1-based). */
    int *pos = (int *)std::malloc(sizeof(int) * (size_t)(K + 1));
    if (!pos) return 0;
    for (int i = 1; i <= K; ++i) pos[T[i]] = i;
    std::free(T);

    int *L = (int *)std::malloc(sizeof(int) * (size_t)(N + 2));
    int *R = (int *)std::malloc(sizeof(int) * (size_t)(N + 2));
    if (!L || !R) return 0;
    for (int r = 1; r <= N; ++r) {
        L[r] = 1;
        R[r] = M;
    }

    const int outCap = (N + M + 2) * 10;
    char *out = (char *)std::malloc((size_t)outCap);
    if (!out) return 0;
    int olen = 0;
    int accepted = 0;

    for (int v = 1; v <= K; ++v) {
        const int p = pos[v];
        const int i = (p - 1) / M + 1;
        const int j = (p - 1) % M + 1;
        if (j < L[i] || j > R[i]) continue;

        for (int r = 1; r < i; ++r)
            if (R[r] > j) R[r] = j;
        for (int r = i + 1; r <= N; ++r)
            if (L[r] < j) L[r] = j;

        if (accepted) out[olen++] = ' ';
        {
            char tmp[12];
            int tl = 0;
            int vv = v;
            do {
                tmp[tl++] = (char)('0' + vv % 10);
                vv /= 10;
            } while (vv > 0);
            while (tl > 0) out[olen++] = tmp[--tl];
        }
        ++accepted;
    }
    out[olen++] = '\n';
    std::fwrite(out, 1, (size_t)olen, stdout);
    return 0;
}
