// LOJ displayId 3896 / API id 42381 -- "NOIP2022" plant flowers (C-shape and F-shape counting)
// Time 1000 ms, memory 512 MiB, file IO: plant.in / plant.out, checker lines.
//
// Problem (0-indexed here): grid n x m, a[i][j]=0 means usable, 1 means pit.
// C-shape tuple (x1,x2,y0,y1,y2): x1+1 < x2, y0 < y1, y0 < y2, all cells of
//   row x1 [y0..y1], row x2 [y0..y2], column y0 [x1..x2] usable.
// F-shape tuple (x1,x2,x3,y0,y1,y2): x1+1 < x2 < x3, y0 < y1, y0 < y2, all cells of
//   row x1 [y0..y1], row x2 [y0..y2], column y0 [x1..x3] usable.
// Output (c*V_C mod 998244353, f*V_F mod 998244353) for each test case.
//
// ---------------------------------------------------------------------------
// Proof / derivation
// ---------------------------------------------------------------------------
// Let R[i][j] = number of consecutive usable cells starting at (i,j) going right
// (R[i][j] = 0 if the cell itself is a pit). Let A[i][j] = R[i][j] - 1: the number
// of admissible positions of y1 (resp. y2) when the left end of a horizontal run
// starts at column j, because y1 must satisfy j < y1 <= j + R[i][j] - 1.
// A horizontal run needs at least one step to the right, so a row contributes only
// when A >= 1.
//
// Let e(i,j) be the last row of the maximal usable vertical run of column j that
// starts at row i (all rows i..e(i,j) usable in column j).
//
// Count of C-shapes: fix the top-left corner (x1,y0) = (i,j) with a[i][j] usable.
//   * y1 has exactly A[i][j] choices (independent of everything below).
//   * x2 must satisfy x2 >= i+2 (from x1+1 < x2) and x2 <= e(i,j) (the vertical
//     segment must be usable), and for each x2 the value y2 has A[x2][j] choices.
//   Therefore contribution = A[i][j] * sum_{x2=i+2..e} A[x2][j], and the sum is
//   D[i+2][j] where D[k][j] = sum_{t=k..e} A[t][j] on the same vertical run.
//
// Count of F-shapes: same top-left corner; y1 has A[i][j] choices; x2 ranges over
//   [i+2, e-1] (it needs an x3 strictly below and x3 <= e), y2 has A[x2][j]
//   choices, and x3 ranges over [x2+1, e] -> (e - x2) choices. Hence the inner
//   double sum is sum_{x2=i+2..e-1} A[x2][j]*(e-x2) = S[i+2][j], where
//   S[k][j] = sum_{t=k..e} A[t][j]*(e-t) (the t=e term is 0).
//   Contribution = A[i][j] * S[i+2][j].
//
// No double counting: a planted cell set determines its tuple uniquely --
// y0 is the leftmost planted column; in column y0 the planted rows are exactly
// x1..x2 (C) or x1..x3 (F), so x1 is the topmost and x2 (resp. x3) the bottommost
// planted row of that column; x2 for F is the other row that has cells right of
// y0; y1,y2 are the right ends of those two rows. A set produced by a C-shape has
// 2 occupied rows and one produced by an F-shape has 3, so the two counts never
// overlap either. Thus counting tuples counts distinct plantings.
//
// Both D and S are suffix sums inside a vertical run, so a single bottom-up pass
// per column computes them in O(n) time and O(1) extra space per cell. Total
// O(n*m) per test case, O(n*m) memory.
//
// Implementation notes (guard rails):
//   * all arithmetic on long long with the modulus applied at each step;
//   * no division, no shifts, no dependence on signed overflow;
//   * the vertical-run end e is rebuilt on every column and reset to -1 on a pit
//     (a pit breaks the run, so a farther row must never borrow a suffix sum);
//   * the guard i+2 < n and R[i+1][j] > 0 make every D/S index start on a usable
//     cell, so no suffix sum that crosses a pit can ever be used.
// ---------------------------------------------------------------------------

#include <cstdio>

static const int MOD = 998244353;
static const int MAXN = 1000;
static const int MAXM = 1000;

static char grid[MAXM + 4];
static int R[MAXN][MAXM];  // R[i][j]: usable run length to the right, 0 on a pit
static int D[MAXN][MAXM];  // D[i][j]: sum A[k][j] over the run from i down to its end
static int S[MAXN][MAXM];  // S[i][j]: sum A[k][j]*(end-k) over the run from i to its end

int main() {
    if (freopen("plant.in", "r", stdin) == NULL) return 0;
    if (freopen("plant.out", "w", stdout) == NULL) return 0;

    int T = 0, tid = 0;
    if (scanf("%d %d", &T, &tid) != 2) return 0;

    while (T--) {
        int n = 0, m = 0, c = 0, f = 0;
        if (scanf("%d %d %d %d", &n, &m, &c, &f) != 4) return 0;

        for (int i = 0; i < n; i++) {
            if (scanf("%s", grid) != 1) return 0;
            int run = 0;
            for (int j = m - 1; j >= 0; j--) {
                if (grid[j] == '0') run++;
                else run = 0;
                R[i][j] = run;
            }
        }

        long long VC = 0, VF = 0;
        for (int j = 0; j < m; j++) {
            int e = -1;  // bottom row of the current usable vertical run
            for (int i = n - 1; i >= 0; i--) {
                if (R[i][j] == 0) {  // pit: finishes the run and blocks all sums below
                    e = -1;
                    continue;
                }
                if (e < 0) e = i;  // first usable cell seen from below starts a run

                int A = R[i][j] - 1;
                int below = (i + 1 < n) && (R[i + 1][j] > 0);

                D[i][j] = (int)((A + (below ? D[i + 1][j] : 0)) % MOD);
                S[i][j] = (int)(((long long)A * (e - i) + (below ? S[i + 1][j] : 0)) % MOD);

                if (A > 0 && i + 2 < n && R[i + 1][j] > 0 && R[i + 2][j] > 0) {
                    VC = (VC + (long long)A * D[i + 2][j]) % MOD;
                    VF = (VF + (long long)A * S[i + 2][j]) % MOD;
                }
            }
        }

        printf("%lld %lld\n", (long long)c * VC % MOD, (long long)f * VF % MOD);
    }
    return 0;
}
