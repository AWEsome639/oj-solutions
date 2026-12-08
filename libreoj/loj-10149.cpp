// LibreOJ 10149  "YBT 5.1 Example 3" -- Convex Polygon Triangulation
// displayId = API id = 10149 ;  1000 ms / 512 MiB ;  checker = lines
//
// Problem: convex polygon with N vertices, vertex i has positive integer weight w[i].
// Triangulate it into N-2 non-overlapping triangles by N-3 non-crossing diagonals.
// Minimize the sum over all triangles of the product of the weights of its 3 vertices.
//
// ---------------------------------------------------------------------------
// Derivation (why the DP below is exact)
// ---------------------------------------------------------------------------
// Let P(i,j) be the sub-polygon formed by consecutive vertices i, i+1, ..., j
// (indices on the convex hull, so j-i >= 1; the "polygon" with j-i == 1 is just
// the edge (i,j) and needs no triangle).
//
// Lemma 1. In every triangulation of P(i,j) with j-i >= 2, the hull edge (i,j)
//          is a side of exactly one triangle, and that triangle is (i,k,j) for
//          some k strictly between i and j.
// Proof. Edge (i,j) must be covered by some triangle of the triangulation, and
//        that triangle uses two other vertices of P(i,j); with a convex
//        polygon the third vertex is one of i+1..j-1. Uniqueness: two distinct
//        triangles sharing edge (i,j) would overlap in positive area.
//
// Lemma 2. Removing that triangle (i,k,j) splits the remaining triangles into
//          a triangulation of P(i,k) and one of P(k,j), and conversely any
//          pair of such triangulations together with (i,k,j) is a valid
//          triangulation of P(i,j).
// Proof. The chord (i,k) and the chord (k,j) separate the polygon; no triangle
//        may cross a chord, so every remaining triangle lies inside exactly one
//        of the two sub-polygons. Both directions are immediate, and the two
//        sub-problems are independent because their triangle sets are disjoint.
//
// Therefore, writing cost(i,k,j) = w[i]*w[k]*w[j]:
//     dp[i][j] = min_{i<k<j} ( dp[i][k] + dp[k][j] + cost(i,k,j) ),
//     dp[i][i+1] = 0                                    (no triangle needed),
// and dp[0][N-1] is the answer. Induction on j-i proves optimality: the optimal
// triangulation's triangle over (i,j) uses some k, and by the induction
// hypothesis both parts are at least the DP values, while the DP candidate for
// that k is achievable; taking the minimum over k is thus exact.
//
// ---------------------------------------------------------------------------
// Numerics
// ---------------------------------------------------------------------------
// w[i] < 1e9 and N <= 50, so at most N-2 = 48 triangles, each product
// < (1e9)^3 = 1e27, total < 4.8e28.  Signed __int128 holds up to
// 2^127-1 ~ 1.70e38, leaving > 3000x headroom, and INF = 2^126 is far above
// any reachable candidate, so no candidate overflows and no silent clamping is
// used anywhere.  A 64-bit accumulator would overflow, hence __int128.
//
// Complexity: O(N^3) time (<= 125000 transitions at N = 50), O(N^2) memory.
//
// ---------------------------------------------------------------------------
// Edge cases handled explicitly (no silent clamping)
// ---------------------------------------------------------------------------
//  * N < 3: the polygon cannot be triangulated at all (it would need N-2 <= 0
//    triangles), so the empty sum 0 is printed.  The statement assumes N >= 3;
//    this branch is a defensive, documented choice.
//  * N == 3: exactly one triangle, dp[i][i+1] = 0 leaves 1*w0*w1*w2.
//  * Reading: the N weights are read with >>, so arbitrary line breaks and
//    extra whitespace between them are accepted.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

typedef __int128 i128;

static std::string to_string_i128(i128 v) {
    // v is always >= 0 in this problem (positive weights, empty sum 0).
    if (v == 0) return "0";
    std::string s;
    while (v > 0) {
        s.push_back(static_cast<char>('0' + static_cast<int>(v % 10)));
        v /= 10;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);

    int n = 0;
    if (!(std::cin >> n)) return 0;              // empty input: nothing to do
    std::vector<long long> w(static_cast<size_t>(n < 0 ? 0 : n), 0);
    for (int i = 0; i < n; ++i) std::cin >> w[i];

    if (n < 3) {                                  // see "Edge cases" above
        std::cout << 0 << '\n';
        return 0;
    }

    const i128 INF = static_cast<i128>(1) << 126;
    std::vector<std::vector<i128> > dp(
        static_cast<size_t>(n), std::vector<i128>(static_cast<size_t>(n), 0));

    // dp[i][i+1] = 0 is already the initialization.
    for (int len = 2; len < n; ++len) {           // len = j - i
        for (int i = 0; i + len < n; ++i) {
            int j = i + len;
            i128 best = INF;
            for (int k = i + 1; k < j; ++k) {
                i128 cand = dp[i][k] + dp[k][j] +
                            static_cast<i128>(w[i]) * w[k] * w[j];
                if (cand < best) best = cand;
            }
            dp[i][j] = best;
        }
    }

    std::cout << to_string_i128(dp[0][n - 1]) << '\n';
    return 0;
}
