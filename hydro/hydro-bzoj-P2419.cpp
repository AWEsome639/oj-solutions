// BZOJ 2419 -- Resistance
// Equivalent resistance between node 1 and node N of a resistor network.
//
// Derivation (DC circuit, Kirchhoff's laws):
//   For an edge (u,v) with resistance r the current is
//       I = (phi(u) - phi(v)) / r = g * (phi(u) - phi(v)),   g = 1/r (conductance).
//   Kirchhoff's current law at every node except the two terminals:
//       sum of currents leaving the node = injected current.
//   Using the Laplacian L (L[u][u] += g, L[v][v] += g, L[u][v] -= g, L[v][u] -= g)
//   the whole network obeys  L * phi = I_inj.
//   Ground node N (phi(N) = 0) and push exactly 1 ampere into node 1:
//       I_inj[1] = +1, I_inj[i] = 0 for every other non grounded node.
//   Then phi(1) - phi(N) = phi(1) = R_eq * 1A, so the solved potential of node 1
//   is numerically equal to the equivalent resistance.
//   The reduced system (all nodes but the grounded ones) is what we solve.
//
// A resistor of 0 ohm is an ideal wire: its two endpoints are the same electric
// node, so those endpoints are merged with a DSU before the linear system is
// built (1/0 would otherwise be an infinity).  Self loops carry no current.
//
// Complexity: O(N^3) per test case for the elimination (N <= 200 in the
// original data) plus O(M) for reading, M <= 50000.  Multiple test cases are
// read until EOF.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

static vector<int> dsu;

static int findRoot(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}

static void unite(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a != b) dsu[a] = b;
}

int main() {
    char tok[64];
    // The old BZOJ test data of some problems starts with a non numeric header
    // word (for example "Uncompress").  Reading the first token of every test
    // case through strtol and silently skipping anything that is not a pure
    // integer makes the reader valid for both the plain and the header form.
    while (scanf("%63s", tok) == 1) {
        char *endp = NULL;
        long first = strtol(tok, &endp, 10);
        if (endp == tok || endp == NULL || *endp != '\0') continue;  // header word
        int n = (int)first;
        int m = 0;
        if (scanf("%d", &m) != 1) break;
        if (m < 0) m = 0;
        if (n <= 0) {                    // nothing meaningful, but keep in sync
            for (int i = 0; i < m; i++) { int x, y, r; if (scanf("%d%d%d", &x, &y, &r) != 3) break; }
            continue;
        }

        vector<int> eu(m), ev(m), er(m);
        for (int i = 0; i < m; i++) {
            if (scanf("%d%d%d", &eu[i], &ev[i], &er[i]) != 3) { eu[i] = ev[i] = 0; er[i] = 1; }
        }

        // Merge every pair joined by an ideal (0 ohm) wire.
        dsu.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) dsu[i] = i;
        for (int i = 0; i < m; i++) {
            int u = eu[i], v = ev[i];
            if (u < 1 || u > n || v < 1 || v > n) continue;
            if (er[i] == 0) unite(u, v);
        }

        if (findRoot(1) == findRoot(n)) {  // terminals shorted by ideal wires
            printf("0.00\n");
            continue;
        }

        // Compact component ids, the component of node n is the ground.
        vector<int> cid(n + 1, -1);
        int nc = 0;
        for (int i = 1; i <= n; i++) {
            int rt = findRoot(i);
            if (cid[rt] < 0) cid[rt] = nc++;
        }
        int ground = cid[findRoot(n)];

        // Map every non grounded component to a row index.
        vector<int> rowOf(nc, -1);
        int k = 0;
        for (int c = 0; c < nc; c++) if (c != ground) rowOf[c] = k++;

        // Augmented matrix: K unknowns plus one right hand side column,
        // stored as one contiguous block (row major) for cache locality.
        int w = k + 1;
        vector<double> a((size_t)k * (size_t)w, 0.0);
        vector<double> scale(k, 1.0);

        for (int i = 0; i < m; i++) {
            int u = eu[i], v = ev[i], r = er[i];
            if (u < 1 || u > n || v < 1 || v > n) continue;
            if (r <= 0) continue;           // merged already / ideal wire
            if (u == v) continue;           // self loop: no current anywhere
            int cu = cid[findRoot(u)];
            int cv = cid[findRoot(v)];
            if (cu == cv) continue;
            double g = 1.0 / (double)r;
            int ru = rowOf[cu], rv = rowOf[cv];
            if (ru >= 0) a[(size_t)ru * w + ru] += g;
            if (rv >= 0) a[(size_t)rv * w + rv] += g;
            if (ru >= 0 && rv >= 0) { a[(size_t)ru * w + rv] -= g; a[(size_t)rv * w + ru] -= g; }
        }

        int src = rowOf[cid[findRoot(1)]];
        if (src >= 0) a[(size_t)src * w + k] += 1.0;     // inject exactly one ampere at node 1

        for (int i = 0; i < k; i++) {
            double mx = 0.0;
            for (int j = 0; j < k; j++) mx = max(mx, fabs(a[(size_t)i * w + j]));
            scale[i] = (mx > 0.0) ? mx : 1.0;
        }

        // Gauss elimination with scaled partial pivoting.
        for (int col = 0; col < k; col++) {
            int piv = -1;
            double best = 0.0;
            for (int r = col; r < k; r++) {
                double val = fabs(a[(size_t)r * w + col]) / scale[r];
                if (val > best) { best = val; piv = r; }
            }
            if (piv < 0 || fabs(a[(size_t)piv * w + col]) <= 1e-13 * scale[piv]) continue;  // singular column
            if (piv != col) {
                for (int c = 0; c <= k; c++) swap(a[(size_t)piv * w + c], a[(size_t)col * w + c]);
                swap(scale[piv], scale[col]);
            }
            double p = a[(size_t)col * w + col];
            for (int r = col + 1; r < k; r++) {
                double f = a[(size_t)r * w + col] / p;
                if (f == 0.0) continue;
                a[(size_t)r * w + col] = 0.0;
                for (int c = col + 1; c <= k; c++)
                    a[(size_t)r * w + c] -= f * a[(size_t)col * w + c];
            }
        }

        vector<double> phi(k, 0.0);
        for (int i = k - 1; i >= 0; i--) {
            if (fabs(a[(size_t)i * w + i]) <= 1e-13 * scale[i]) { phi[i] = 0.0; continue; }
            double s = a[(size_t)i * w + k];
            for (int j = i + 1; j < k; j++) s -= a[(size_t)i * w + j] * phi[j];
            phi[i] = s / a[(size_t)i * w + i];
        }

        double ans = (src >= 0) ? phi[src] : 0.0;
        if (!(fabs(ans) <= 1e300)) ans = 0.0;   // guard against nan/inf from bad data
        if (fabs(ans) < 5e-3) ans = 0.0;    // avoid printing "-0.00"
        printf("%.2f\n", ans);
    }
    return 0;
}
