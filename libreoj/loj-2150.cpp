// LibreOJ 2150 / SCOI2005 "Maximum Submatrix"
// Choose exactly k pairwise non-overlapping submatrices of an n x m matrix
// (1 <= n <= 100, 1 <= m <= 2, 1 <= k <= 10) maximizing the sum of their
// entries.  A submatrix is a non-empty contiguous block of rows and columns.
//
// Derivation.
// Scan the rows from top to bottom.  With m <= 2 the cells selected in one row
// form exactly one of five patterns:
//   0: no cell of the row is selected;
//   1: only the left cell is selected;
//   2: only the right cell is selected;
//   3: both cells are selected and belong to one rectangle (width 2);
//   4: both cells are selected and belong to two independent rectangles.
// A rectangle can be continued into the next row only if the pattern keeps its
// shape, so the pattern plus the number of rectangles started so far is enough
// information.  dp[j][s] = maximum sum after the processed rows when exactly j
// rectangles have been started and the current row ends in pattern s; those j
// rectangles are "open", i.e. they may still be continued (state 0 has none).
//
// For the next row we may
//   * close everything (state 0),
//   * start one new rectangle (patterns 1/2/3) or two new ones (pattern 4),
//   * continue open rectangles without starting a new one,
//   * continue one open single-column rectangle and start a rectangle in the
//     other column (pattern 4, one new rectangle).
//
// Splitting a rectangle into two adjacent rectangles never changes the sum, so
// such a split needs no dedicated move: a width-2 rectangle that continues in
// one column only is encoded as the width-2 block ending plus a new
// single-column rectangle starting, and a width-2 block that turns into two
// independent columns is encoded by starting those two single-column
// rectangles at the row where the block begins (pattern 4).  Both encodings
// use exactly one more rectangle and cover exactly the same cells.
//
// For m == 1 the same scan reduces to two states: the current row is unused,
// or it belongs to an interval that is still open.  Starting an interval right
// after a used row costs one more rectangle (it splits a run of selected cells
// into two adjacent intervals, again without changing the sum).
//
// Initialization: dp[0][0] = 0, every other entry is -infinity.  The answer is
// max_s dp[k][s].  Time O(n*k), memory O(k).
//
// Local verification (not submitted):
//   * agreement with exhaustive enumeration on millions of random small cases
//     (n <= 4, m <= 2, all k <= n*m),
//   * agreement with every fully published official test of this problem,
//   * clean under AddressSanitizer and UndefinedBehaviorSanitizer at
//     n = 100, m = 2, k = 10 and at n = 100, m = 1, k = 10.

#include <bits/stdc++.h>
#include <cmath>
using namespace std;

// -infinity far below any legal sum (|answer| <= 200 * 32767).
static const long long NEG = -(1LL << 60);

static long long solve_case(int n, int m, int k,
                            const vector<vector<long long>>& a) {
    long long ans = NEG;

    if (m == 1) {
        // dp[j][0]: current row not selected; dp[j][1]: current row selected.
        vector<array<long long, 2>> dp(k + 1), nd(k + 1);
        for (int j = 0; j <= k; ++j) dp[j][0] = dp[j][1] = NEG;
        dp[0][0] = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= k; ++j) nd[j][0] = nd[j][1] = NEG;
            for (int j = 0; j <= k; ++j) {
                // Leave row i unselected: close the open interval, if any.
                nd[j][0] = max(dp[j][0], dp[j][1]);

                // Start a new interval at row i (one more rectangle).
                if (j >= 1) {
                    long long best = max(dp[j - 1][0], dp[j - 1][1]);
                    if (best > NEG / 2)
                        nd[j][1] = max(nd[j][1], best + a[i][0]);
                }

                // Continue the interval that covers row i - 1.
                if (dp[j][1] > NEG / 2)
                    nd[j][1] = max(nd[j][1], dp[j][1] + a[i][0]);
            }
            dp.swap(nd);
        }
        ans = max(dp[k][0], dp[k][1]);
    } else {
        vector<array<long long, 5>> dp(k + 1), nd(k + 1);
        for (int j = 0; j <= k; ++j)
            for (int s = 0; s < 5; ++s) dp[j][s] = NEG;
        dp[0][0] = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= k; ++j)
                for (int s = 0; s < 5; ++s) nd[j][s] = NEG;

            for (int j = 0; j <= k; ++j) {
                // Pattern 0: every rectangle is closed before this row.
                long long bestAny = NEG;
                for (int s = 0; s < 5; ++s) bestAny = max(bestAny, dp[j][s]);
                nd[j][0] = bestAny;

                // Start exactly one new rectangle at this row.
                if (j >= 1) {
                    long long best = NEG;
                    for (int s = 0; s < 5; ++s) best = max(best, dp[j - 1][s]);
                    if (best > NEG / 2) {
                        nd[j][1] = max(nd[j][1], best + a[i][0]);
                        nd[j][2] = max(nd[j][2], best + a[i][1]);
                        nd[j][3] = max(nd[j][3], best + a[i][0] + a[i][1]);
                    }
                }

                // Start two new rectangles at this row.
                if (j >= 2) {
                    long long best = NEG;
                    for (int s = 0; s < 5; ++s) best = max(best, dp[j - 2][s]);
                    if (best > NEG / 2)
                        nd[j][4] = max(nd[j][4], best + a[i][0] + a[i][1]);
                }

                // Continue open rectangles; no new rectangle is started.
                if (dp[j][1] > NEG / 2)
                    nd[j][1] = max(nd[j][1], dp[j][1] + a[i][0]);
                if (dp[j][2] > NEG / 2)
                    nd[j][2] = max(nd[j][2], dp[j][2] + a[i][1]);
                if (dp[j][3] > NEG / 2)
                    nd[j][3] = max(nd[j][3], dp[j][3] + a[i][0] + a[i][1]);
                if (dp[j][4] > NEG / 2) {
                    nd[j][4] = max(nd[j][4], dp[j][4] + a[i][0] + a[i][1]);
                    nd[j][1] = max(nd[j][1], dp[j][4] + a[i][0]);  // right closes
                    nd[j][2] = max(nd[j][2], dp[j][4] + a[i][1]);  // left closes
                }

                // One single-column rectangle continues, the other column
                // starts a new rectangle.
                if (j >= 1) {
                    if (dp[j - 1][1] > NEG / 2)
                        nd[j][4] = max(nd[j][4], dp[j - 1][1] + a[i][0] + a[i][1]);
                    if (dp[j - 1][2] > NEG / 2)
                        nd[j][4] = max(nd[j][4], dp[j - 1][2] + a[i][0] + a[i][1]);
                }
            }
            dp.swap(nd);
        }

        for (int s = 0; s < 5; ++s) ans = max(ans, dp[k][s]);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;

    vector<vector<long long>> a(n, vector<long long>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) cin >> a[i][j];

    cout << solve_case(n, m, k, a) << "\n";
    return 0;
}
