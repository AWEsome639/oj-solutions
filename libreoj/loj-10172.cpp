// LOJ #10172 -- "Spread Jam" (Yibentong 5.4, exercise 1)
// Grid N x M, three jam colours 1..3, adjacent cells (up/down/left/right)
// must get different colours.  Row K is already painted and immutable.
// Count the number of valid paintings modulo 10^6; print 0 if impossible.
// Constraints: 1 <= N <= 10000, 1 <= M <= 5.
//
// MODEL
// -----
// A row is one of P patterns p = (p_0..p_{M-1}) in {0,1,2}^M with
// p_j != p_{j+1}.  P = 3 * 2^(M-1) <= 48.  Rows p, q are compatible iff
// p_j != q_j for every column j; denote that predicate by T[p][q] (0/1).
// T is symmetric (the predicate is symmetric in p and q).
//
// The pinned row K = r separates the grid: given row K, rows 1..K-1 and
// rows K+1..N do not interact (their only coupling was through row K).
// Therefore the answer is A * B mod 10^6 with
//     A = #ways to colour rows 1..K   (row K pinned to r)
//     B = #ways to colour rows K..N   (row K pinned to r)
// and with e_r the indicator vector of pattern r:
//     A = 1^T T^(K-1) e_r,   B = 1^T T^(N-K) e_r.
// Both are obtained by applying the linear map x -> T x a number of times.
// No matrix exponentiation is needed: N <= 10^4 and P <= 48, so the total
// work is O(N * P^2) <= 10^4 * 48^2 = 2.3 * 10^7 additions.
//
// CORRECTNESS
// -----------
// Invariant: after t applications, v_t = T^t e_r; that is, v_t[p] equals
// the number of colourings of rows K-t..K in which row K-t has pattern p
// and row K has pattern r.
//   Base t = 0: nothing is added above row K, so v_0 = e_r (one way).
//   Step: a colouring of rows K-t-1..K whose top row is p is obtained by
//   choosing the pattern q of row K-t (v_t[q] ways) with T[p][q] = 1;
//   summing over q gives exactly (T v_t)[p].
// Thus v_{K-1} counts the rows 1..K and A = 1^T v_{K-1}.  Because T is
// symmetric the same invariant read from the other side gives B, and the
// two halves share only the pinned row, so their product is the number of
// full-grid colourings.  Multiplication modulo 10^6 is correct because it
// commutes with the transition map; note 10^6 is not prime, so no inverse
// is ever taken and none is needed (only additions and multiplications).
//
// EDGE CASES
// ----------
// * M = 1: P = 3, horizontally unconstrained.  A = 2^(K-1), B = 2^(N-K).
// * N = 1: then K = 1 and A = B = 1, answer is 1 iff the pinned row is
//   horizontally valid (otherwise 0).
// * pinned row with equal neighbours: 0.
// * pinned value outside 1..3 (defensive): 0.
// * All arithmetic uses 64-bit temporaries before reducing modulo 10^6,
//   so no overflow occurs.
#include <cstdio>
#include <vector>

static const int MOD = 1000000;

// Returns 1^T T^steps e_w mod MOD, i.e. the number of ways to attach
// 'steps' further rows on one side of a row pinned to pattern w.
static int countSide(int w, int steps, int P,
                     const std::vector<std::vector<int> >& adj) {
    std::vector<int> v(P, 0), nv(P, 0);
    v[w] = 1;
    for (int t = 0; t < steps; ++t) {
        for (int p = 0; p < P; ++p) {
            long long s = 0;
            const std::vector<int>& a = adj[p];
            for (size_t i = 0; i < a.size(); ++i) s += v[a[i]];
            nv[p] = static_cast<int>(s % MOD);
        }
        v.swap(nv);
    }
    long long res = 0;
    for (int p = 0; p < P; ++p) res += v[p];
    return static_cast<int>(res % MOD);
}

int main() {
    int N, M, K;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    if (scanf("%d", &K) != 1) return 0;
    std::vector<int> pinned(M);
    for (int j = 0; j < M; ++j) {
        if (scanf("%d", &pinned[j]) != 1) return 0;
        --pinned[j];                     // 1..3 -> 0..2
    }
    if (K < 1 || K > N) { printf("0\n"); return 0; }
    for (int j = 0; j < M; ++j) {
        if (pinned[j] < 0 || pinned[j] > 2) { printf("0\n"); return 0; }
    }

    // Enumerate all horizontally valid row patterns.
    int total = 1;
    for (int i = 0; i < M; ++i) total *= 3;
    std::vector<std::vector<int> > pat;
    for (int mask = 0; mask < total; ++mask) {
        std::vector<int> row(M);
        int x = mask;
        for (int j = 0; j < M; ++j) { row[j] = x % 3; x /= 3; }
        bool ok = true;
        for (int j = 1; j < M; ++j) {
            if (row[j] == row[j - 1]) { ok = false; break; }
        }
        if (ok) pat.push_back(row);
    }
    int P = static_cast<int>(pat.size());

    // Locate the pinned pattern; absent => impossible.
    int r = -1;
    for (int p = 0; p < P && r < 0; ++p) {
        bool same = true;
        for (int j = 0; j < M; ++j) {
            if (pat[p][j] != pinned[j]) { same = false; break; }
        }
        if (same) r = p;
    }
    if (r < 0) { printf("0\n"); return 0; }

    // adj[p] = patterns compatible (differ in every column) with p.
    std::vector<std::vector<int> > adj(P);
    for (int p = 0; p < P; ++p) {
        for (int q = 0; q < P; ++q) {
            bool ok = true;
            for (int j = 0; j < M; ++j) {
                if (pat[p][j] == pat[q][j]) { ok = false; break; }
            }
            if (ok) adj[p].push_back(q);
        }
    }

    long long above = countSide(r, K - 1, P, adj);
    long long below = countSide(r, N - K, P, adj);
    printf("%lld\n", (above * below) % MOD);
    return 0;
}
