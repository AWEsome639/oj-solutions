// LibreOJ 2122 - "HEOI2015 / Xiao Z's Rooms"
// Count the number of ways to open walls so that every room is connected and
// there is exactly one path between any two rooms, modulo 10^9.
//
// DERIVATION (why this is a spanning-tree count)
// ---------------------------------------------
// Model the house as a graph G: one vertex per room ('.'), one edge between two
// vertices whose cells share a side.  "Open a wall" = keep that edge.
//   * "all rooms can reach each other"      => the kept edge set is connected;
//   * "exactly one path between any two"    => the kept edge set is acyclic
//                                              (a cycle would give two paths).
// A connected acyclic subgraph that spans every vertex is exactly a spanning
// tree, and every spanning tree gives a valid scheme.  Hence the answer is the
// number of spanning trees of G.
//
// MATRIX-TREE THEOREM
// -------------------
// Let L = D - A be the Laplacian of G (D = diagonal degrees, A = adjacency).
// Then every cofactor det(L without row i and column j) with i == j equals the
// number of spanning trees; L is singular (rows sum to 0), so deleting the last
// row and column is enough: answer = det(L') where L' = L[0..V-2][0..V-2].
//
// WHY EUCLIDEAN ELIMINATION (the trap of this problem)
// ----------------------------------------------------
// The modulus is 10^9 = 2^9 * 5^9, which is NOT prime, so a pivot such as 2 or 5
// has no inverse modulo 10^9: ordinary Gaussian elimination that divides by the
// pivot is invalid (even a "modular inverse" exists only for units).  Instead we
// only use the two determinant-preserving row operations:
//     R_i <- R_i - t * R_j    (t integer, determinant unchanged)
//     R_i <-> R_j             (determinant changes sign)
// For each column i and each row j > i, repeat: t = a[i][i] / a[j][i] (integer
// division), subtract t * row j from row i, then swap rows i and j.  This is
// Euclid's algorithm applied to the pair (a[i][i], a[j][i]); the pair strictly
// decreases (remainder step) so after finitely many iterations a[j][i] = 0.
// After column i is cleared the matrix is upper triangular, therefore
//     det == (-1)^(#swaps) * product(a[i][i])   (mod 10^9).
// No inverse is ever needed, so composite moduli are handled correctly.
//
// COMPLEXITY
// ----------
// V <= 81 vertices (9 x 9).  The elimination is O(V^3 * log MOD) elementary
// operations in the worst case, about 2*10^7 for V = 80: far below the limits
// (1000 ms / 256 MiB).
//
// EDGE CASES (no silent clamping: every branch is deliberate)
// -----------------------------------------------------------
//   V = 0 : no rooms at all; the empty scheme is the only one, and the empty
//           determinant is 1 by convention -> print 1.
//   V = 1 : one room, nothing to open; exactly one scheme -> print 1.
//   disconnected rooms : L' is singular -> det = 0 -> print 0 (correct: no
//           scheme can connect them).
//   answer divisible by 10^9 : the elimination may produce a zero diagonal,
//           which correctly yields 0.
//
// ASCII only; no <cmath> is needed.

#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const long long MOD = 1000000000LL;  // 10^9

// Determinant modulo MOD (MOD may be composite).  Euclidean elimination:
// only integer row subtraction and row swaps are used, never a division.
static long long detMod(vector<vector<long long> > a) {
    int n = (int)a.size();
    long long ans = 1 % MOD;  // tracks (-1)^(number of row swaps)
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            while (a[j][i] != 0) {
                long long t = a[i][i] / a[j][i];  // floor is exact: 0 <= values
                for (int k = i; k < n; k++) {
                    a[i][k] = (a[i][k] - t * a[j][k]) % MOD;
                    if (a[i][k] < 0) a[i][k] += MOD;
                }
                swap(a[i], a[j]);
                ans = MOD - ans;              // one swap flips the sign
                if (ans == MOD) ans = 0;      // -0 stays 0
            }
        }
        if (a[i][i] == 0) return 0;           // singular modulo MOD
        ans = ans * a[i][i] % MOD;
    }
    return ans % MOD;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // Assign one id to every room; -1 marks a pillar.
    vector<vector<int> > id(n, vector<int>(m, -1));
    char buf[64];
    int V = 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%63s", buf) != 1) return 0;
        for (int j = 0; j < m; j++) {
            if (buf[j] == '.') id[i][j] = V++;
        }
    }

    if (V <= 1) {  // empty house or a single room: exactly one scheme
        printf("1\n");
        return 0;
    }

    // Reduced Laplacian L' (delete the last vertex's row and column).
    vector<vector<long long> > a(V - 1, vector<long long>(V - 1, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u = id[i][j];
            if (u < 0) continue;
            // only right and down edges, so each edge is processed once
            const int di[2] = {0, 1};
            const int dj[2] = {1, 0};
            for (int d = 0; d < 2; d++) {
                int ni = i + di[d], nj = j + dj[d];
                if (ni >= n || nj >= m) continue;
                int v = id[ni][nj];
                if (v < 0) continue;
                if (u != V - 1) a[u][u] += 1;          // degree contribution
                if (v != V - 1) a[v][v] += 1;
                if (u != V - 1 && v != V - 1) {        // -1 on the diagonal copy
                    a[u][v] -= 1;
                    a[v][u] -= 1;
                }
            }
        }
    }
    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < V - 1; j++) {
            if (a[i][j] < 0) a[i][j] += MOD;  // entries are tiny; keep them in [0, MOD)
        }
    }

    printf("%lld\n", detMod(a));
    return 0;
}
