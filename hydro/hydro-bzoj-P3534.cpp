/* Hydro problem bzoj-P3534   [Sdoi2014] Rebuild (Chongjian)
 *
 * Task: an undirected simple graph on N <= 50 cities, every pair (i,j) has
 * probability G[i][j] (0 <= G <= 1, at most 3 decimals) that its road is
 * still usable after the flood.  Compute the probability that exactly N-1
 * roads are usable AND they connect all cities, i.e. that the usable road set
 * is a spanning tree.  The answer may be printed with any number of digits;
 * the judge accepts a relative error <= 1e-4.
 *
 * ---------------------------------------------------------------------------
 * Step 1: expand over spanning trees.
 *
 * For one fixed spanning tree T the event "usable set == E(T)" means: every
 * edge of T survives, every other edge is destroyed.  Those events are
 * disjoint for different T, hence
 *
 *     answer = sum over spanning trees T of
 *                  ( prod_{e in T} p_e ) * ( prod_{e not in T} (1 - p_e) ).
 *
 * Step 2: factor out the "everybody else dies" part.
 *
 *     prod_{e not in T}(1-p_e) = PR * prod_{e in T} 1/(1-p_e),
 *     PR = prod_{all edges e}(1 - p_e),
 *
 * so with weight w_e = p_e / (1-p_e):
 *
 *     answer = PR * sum over spanning trees T of prod_{e in T} w_e.
 *
 * The inner sum is the weighted spanning tree count of the Matrix-Tree
 * (Kirchhoff) theorem: let L[i][i] = sum of w_e over edges at i and
 * L[i][j] = -w_{ij}; delete one row and one column, the determinant is it.
 *
 * Step 3: p_e == 1 is handled exactly, never with an epsilon.
 *
 * If p_e = 1 that edge is in T with certainty, because a tree omitting it has
 * the factor (1-p_e) = 0.  So collect all sure edges first:
 *   - they contain a cycle  =>  no spanning tree contains all of them,
 *     the answer is exactly 0 (a tree has no cycle);
 *   - otherwise they form a forest, contract it with a DSU.  What remains is
 *     an ordinary spanning tree of the contracted graph built from edges with
 *     p < 1, carrying weights w_e on the contracted vertices.  An uncertain
 *     edge inside one contracted component must be destroyed; its factor
 *     (1-p_e) is already inside PR, since PR runs over every uncertain edge,
 *     used in the tree or not;
 *   - if the contracted graph is disconnected when only edges with p > 0 are
 *     used, the answer is exactly 0 again.  This is decided combinatorially
 *     (DSU on components) rather than by "the determinant came out 1e-17",
 *     so the zero answers are exact zeros, not numerical noise.
 *
 * Step 4: arithmetic and output.
 *
 * With N <= 50 the numbers stay inside long double comfortably: det is at
 * most (number of trees = 50^48) * (max weight 999)^49 ~ 1e228, and the
 * statement guarantees a non-zero answer is at least 1e-4, so PR is at most
 * 1e-4/det away from zero.  long double (80-bit on the judge) is used anyway
 * for the determinant, which is the only numerically delicate part; the
 * Laplacian minor is positive definite on a connected graph, hence det > 0.
 * "%.12Lg" prints an exact round-trippable decimal with no trailing zeros,
 * which is a legal answer for this problem and reproduces the sample byte for
 * byte ("0.375").
 *
 * Complexity: O(N^2) input, O(N^2 * alpha) DSU, O(N^3) determinant.
 */
#include <bits/stdc++.h>
using namespace std;

static vector<int> par;   /* sized from N, never a hard-coded bound */

static int Find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

/* Determinant of the leading n x n block of A via Gaussian elimination with
 * partial pivoting.  A is taken by value on purpose: it gets destroyed. */
static long double Det(vector<vector<long double> > A, int n) {
    long double det = 1.0L;
    for (int c = 0; c < n; c++) {
        int piv = c;
        long double best = fabsl(A[c][c]);
        for (int r = c + 1; r < n; r++) {
            long double v = fabsl(A[r][c]);
            if (v > best) { best = v; piv = r; }
        }
        if (best == 0.0L) return 0.0L;              /* singular */
        if (piv != c) { swap(A[piv], A[c]); det = -det; }
        det *= A[c][c];
        if (det == 0.0L) return 0.0L;
        for (int r = c + 1; r < n; r++) {
            long double f = A[r][c] / A[c][c];
            if (f == 0.0L) continue;
            for (int k = c; k < n; k++) A[r][k] -= f * A[c][k];
        }
    }
    return det;
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (N <= 0 || N > 2000) return 0;   /* sanity guard, N <= 50 in fact */

    /* Read the probabilities as text.  "sure" marks a probability of exactly
     * 1; probabilities carry at most three decimals, so the 1e-9 threshold
     * can never confuse 0.999 with 1. */
    vector<vector<long double> > p(N, vector<long double>(N, 0.0L));
    vector<vector<char> > sure(N, vector<char>(N, 0));
    char tok[64];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (scanf("%63s", tok) != 1) return 0;
            long double v = strtold(tok, NULL);
            if (v < 0.0L) v = 0.0L;
            if (v > 1.0L) v = 1.0L;
            p[i][j] = v;
            sure[i][j] = (v >= 1.0L - 1e-9L) ? (char)1 : (char)0;
        }
    }

    /* Step 3a: contract the sure edges; a cycle among them => answer 0. */
    par.assign(N, 0);
    for (int i = 0; i < N; i++) par[i] = i;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (!sure[i][j]) continue;
            int a = Find(i), b = Find(j);
            if (a == b) { printf("0\n"); return 0; }   /* sure cycle */
            par[a] = b;
        }
    }

    /* Compress component labels to 0..K-1. */
    vector<int> cid(N, -1), comp(N, 0);
    int K = 0;
    for (int i = 0; i < N; i++) {
        int r = Find(i);
        if (cid[r] < 0) cid[r] = K++;
        comp[i] = cid[r];
    }

    /* PR = product of (1-p) over every uncertain edge. */
    long double PR = 1.0L;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (!sure[i][j]) PR *= (1.0L - p[i][j]);

    if (K == 1) {
        /* The sure edges already span all cities: they are the only possible
         * tree, and every uncertain road has to be destroyed. */
        printf("%.12Lg\n", PR);
        return 0;
    }

    /* Step 3b: exact connectivity test of the contracted graph, using only
     * edges that can exist (p > 0).  Makes the zero case exact. */
    par.assign(K, 0);
    for (int i = 0; i < K; i++) par[i] = i;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (sure[i][j] || p[i][j] <= 0.0L) continue;
            if (comp[i] == comp[j]) continue;
            int a = Find(comp[i]), b = Find(comp[j]);
            if (a != b) par[a] = b;
        }
    }
    for (int i = 1; i < K; i++)
        if (Find(i) != Find(0)) { printf("0\n"); return 0; }

    /* Step 2: weighted Laplacian on the contracted vertices. */
    vector<vector<long double> > L(K, vector<long double>(K, 0.0L));
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (sure[i][j] || p[i][j] <= 0.0L) continue;
            int a = comp[i], b = comp[j];
            if (a == b) continue;   /* would close a cycle with the sure
                                     * forest; must be absent, already in PR */
            long double w = p[i][j] / (1.0L - p[i][j]);
            L[a][a] += w;
            L[b][b] += w;
            L[a][b] -= w;
            L[b][a] -= w;
        }
    }

    long double det = Det(L, K - 1);        /* delete last row and column */
    long double ans = PR * det;
    if (ans < 0.0L && ans > -1e-15L) ans = 0.0L;    /* kill -0 rounding noise */
    printf("%.12Lg\n", ans);
    return 0;
}
