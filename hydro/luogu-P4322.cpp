#include <bits/stdc++.h>
using namespace std;

// Node 0 is JYY (cost 0, power 0). Node i may be taken only if R[i] is taken.
// Binary search ratio L: node weight becomes P[i] - L * S[i].
// L is feasible iff the best parent-closed set of exactly K+1 nodes
// (root included) has total weight >= 0.

static const int MAXN = 2505;
static const double NEG = -1e18;

int K, N;
int S[MAXN], P[MAXN], R[MAXN];
int sz[MAXN];
vector<double> dp[MAXN];

int main() {
    if (scanf("%d %d", &K, &N) != 2) return 0;
    S[0] = 0;
    P[0] = 0;
    R[0] = -1;
    for (int i = 1; i <= N; ++i) {
        if (scanf("%d %d %d", &S[i], &P[i], &R[i]) != 3) return 0;
    }

    int need = K + 1;  // root plus the K chosen candidates

    // subtree sizes; R[i] < i holds, so a plain backwards sweep is enough
    for (int i = 0; i <= N; ++i) sz[i] = 1;
    for (int i = N; i >= 1; --i) sz[R[i]] += sz[i];

    double lo = 0.0, hi = 0.0;
    for (int i = 1; i <= N; ++i) {
        double r = (double)P[i] / (double)S[i];
        if (r > hi) hi = r;
    }

    for (int it = 0; it < 35; ++it) {
        double mid = (lo + hi) * 0.5;

        // dp[u][j]: best weight of a parent-closed set of j nodes inside
        // subtree(u), where u itself is included whenever j >= 1.
        for (int u = 0; u <= N; ++u) {
            int cap = sz[u] < need ? sz[u] : need;
            dp[u].assign(cap + 1, NEG);
            dp[u][0] = 0.0;
            dp[u][1] = (double)P[u] - mid * (double)S[u];
        }

        // a child always has a larger index than its parent
        for (int u = N; u >= 1; --u) {
            int p = R[u];
            int lp = (int)dp[p].size();
            int lu = (int)dp[u].size();
            int cap = (lp - 1) + (lu - 1);
            int limit = sz[p] < need ? sz[p] : need;
            if (cap > limit) cap = limit;
            vector<double> nd(cap + 1, NEG);
            nd[0] = 0.0;  // take nothing at all from this subtree
            // j >= 1 means p itself is taken; then this child subtree is
            // either skipped (k == 0) or partially used (k >= 1, u taken)
            for (int j = 1; j < lp; ++j) {
                double a = dp[p][j];
                if (a <= NEG * 0.5) continue;
                int kmax = lu - 1;
                if (j + kmax > cap) kmax = cap - j;
                for (int k = 0; k <= kmax; ++k) {
                    double b = dp[u][k];
                    if (b <= NEG * 0.5) continue;
                    double v = a + b;
                    if (v > nd[j + k]) nd[j + k] = v;
                }
            }
            dp[p].swap(nd);
        }

        double best = dp[0].size() > (size_t)need ? dp[0][need] : NEG;
        if (best >= 0.0) lo = mid; else hi = mid;
    }

    printf("%.3f\n", lo);
    return 0;
}
