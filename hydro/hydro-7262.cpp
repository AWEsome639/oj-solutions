// Hydro 7262 | luogu#P3232 [HNOI2013 / JSOI2013] You Zou (random walk)
// Minimise expected total score of a random walk from 1 to n, where the
// m edges get the labels 1..m (each exactly once).
//
// Derivation
// ----------
// Let D[i] = expected number of times the walk DEPARTS from vertex i,
// for i != n (we stop on arrival at n, so D[n] = 0).
// Every departure from j (j != n) picks one of its deg[j] incident edges
// uniformly, hence the expected number of ARRIVALS at i is
//     N[i] = sum_{j ~ i, j != n} D[j] / deg[j].
// The only difference between departures and arrivals at i is the very first
// step, which departs from vertex 1 without an arrival:
//     N[i] + (i == 1) = D[i]      for i != n.
// Combining the two lines gives the linear system (unknowns D[1..n-1]):
//     D[i] - sum_{j ~ i, j != n} D[j] / deg[j] = (i == 1 ? 1 : 0).
//
// Once D is known, the expected number of times edge (u,v) is traversed is
//     E[(u,v)] = (u != n ? D[u]/deg[u] : 0) + (v != n ? D[v]/deg[v] : 0),
// because leaving u towards a fixed neighbour has probability 1/deg[u].
//
// Finally we must inject the labels 1..m into the m edges so that
// sum E[e] * label[e] is minimal.  By the rearrangement inequality the
// largest label must meet the smallest expectation, i.e. sort E descending
// as E_1 >= E_2 >= ... >= E_m and pay sum_k k * E_k.
//
// Complexity: O(n^3) (Gaussian elimination, n <= 500) + O(m log m), memory
// O(n^2 + m).
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 505;

int n, m;
int deg[MAXN];
static double a[MAXN][MAXN + 1];   // dense system, unknowns 1..n-1
double f[MAXN];                    // f[i] = D[i], f[n] = 0
vector<int> eu, ev;

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    eu.resize(m);
    ev.resize(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        eu[i] = u;
        ev[i] = v;
        deg[u]++;
        deg[v]++;
    }

    // ---- build the system over D[1..n-1] -------------------------------
    // Iterative (no recursion); rows/cols 1..n-1 are used, index 0 unused.
    int N = n - 1;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N + 1; j++) a[i][j] = 0.0;
    for (int i = 1; i <= N; i++) {
        a[i][i] = 1.0;
        a[i][N + 1] = (i == 1) ? 1.0 : 0.0;
    }
    for (int k = 0; k < m; k++) {
        int u = eu[k], v = ev[k];
        // an edge touching n never contributes: D[n] = 0
        if (u != n && v != n) {
            a[u][v] -= 1.0 / (double)deg[v];
            a[v][u] -= 1.0 / (double)deg[u];
        }
    }

    // ---- Gaussian elimination with partial pivoting (in place) ----------
    for (int col = 1; col <= N; col++) {
        int piv = col;
        for (int r = col + 1; r <= N; r++)
            if (fabs(a[r][col]) > fabs(a[piv][col])) piv = r;
        if (piv != col)
            for (int c = col; c <= N + 1; c++) {
                double t = a[col][c];
                a[col][c] = a[piv][c];
                a[piv][c] = t;
            }
        double d = a[col][col];
        for (int r = col + 1; r <= N; r++) {
            if (a[r][col] == 0.0) continue;
            double factor = a[r][col] / d;
            a[r][col] = 0.0;
            for (int c = col + 1; c <= N + 1; c++) a[r][c] -= factor * a[col][c];
        }
    }
    // back substitution
    for (int i = N; i >= 1; i--) {
        double s = a[i][N + 1];
        for (int j = i + 1; j <= N; j++) s -= a[i][j] * f[j];
        f[i] = s / a[i][i];
    }
    f[n] = 0.0;

    // ---- expected traversal count of every edge ------------------------
    vector<double> e(m);
    for (int k = 0; k < m; k++) {
        int u = eu[k], v = ev[k];
        double s = 0.0;
        if (u != n) s += f[u] / (double)deg[u];
        if (v != n) s += f[v] / (double)deg[v];
        e[k] = s;
    }
    sort(e.begin(), e.end(), greater<double>());

    // ---- rearrangement inequality: largest label on smallest E ---------
    long double ans = 0.0L;
    for (int k = 0; k < m; k++) ans += (long double)(k + 1) * (long double)e[k];

    printf("%.3f\n", (double)ans);
    return 0;
}
