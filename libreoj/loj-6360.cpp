#include <bits/stdc++.h>
using namespace std;

static const int MAXD = 5;
int n, m;
struct Point { long double x[MAXD]; };
vector<Point> P;
vector<int> orderIdx;
long double center[MAXD];
long double curR2;
vector<int> boundary;
mt19937 rng(712367821u);

inline long double dot(const long double* a, const long double* b) {
    long double s = 0;
    for (int d = 0; d < m; ++d) s += a[d] * b[d];
    return s;
}

// Compute the circumsphere (sphere through all points of S, center in their affine hull)
// Returns false if S is affinely dependent.
bool circumSphere(const vector<int>& S, long double* c, long double& rr) {
    int k = (int)S.size();
    if (k == 0) { for (int d = 0; d < m; ++d) c[d] = 0; rr = -1; return true; }
    for (int d = 0; d < m; ++d) c[d] = P[S[0]].x[d];
    if (k == 1) { rr = 0; return true; }
    long double q[MAXD][MAXD];
    long double a[MAXD][MAXD];
    long double b[MAXD], beta[MAXD];
    int nb = k - 1;
    for (int i = 0; i < nb; ++i) {
        long double v[MAXD], u[MAXD];
        for (int d = 0; d < m; ++d) v[d] = P[S[i + 1]].x[d] - P[S[0]].x[d];
        long double orig = dot(v, v);
        for (int d = 0; d < m; ++d) u[d] = v[d];
        for (int t = 0; t < i; ++t) {
            long double cf = dot(u, q[t]);
            a[i][t] = cf;
            for (int d = 0; d < m; ++d) u[d] -= cf * q[t][d];
        }
        long double n2 = dot(u, u);
        if (n2 <= orig * 1e-26L) return false;
        long double nrm = sqrtl(n2);
        a[i][i] = nrm;
        for (int d = 0; d < m; ++d) q[i][d] = u[d] / nrm;
        b[i] = orig / 2.0L;
    }
    // a is lower triangular (row i has entries t <= i)
    for (int i = 0; i < nb; ++i) {
        long double val = b[i];
        for (int t = 0; t < i; ++t) val -= a[i][t] * beta[t];
        beta[i] = val / a[i][i];
    }
    for (int t = 0; t < nb; ++t)
        for (int d = 0; d < m; ++d) c[d] += beta[t] * q[t][d];
    rr = 0;
    for (int t = 0; t < nb; ++t) rr += beta[t] * beta[t];
    return true;
}

inline long double dist2To(int idx, const long double* c) {
    long double s = 0;
    for (int d = 0; d < m; ++d) {
        long double diff = c[d] - P[idx].x[d];
        s += diff * diff;
    }
    return s;
}

inline bool containsPoint(int idx, const long double* c, long double r2) {
    if (r2 < 0) return false;
    long double tol = 1e-12L * (1.0L + r2);
    return dist2To(idx, c) <= r2 + tol;
}

// Minimal enclosing ball of the (small) boundary set R.
// For affinely independent R this is the circumsphere through all of R.
// For degenerate R, enumerate all affinely independent subsets and take
// the smallest sphere containing R (robust fallback for collinearity etc).
void ballFromBoundary(const vector<int>& R) {
    if (R.empty()) {
        for (int d = 0; d < m; ++d) center[d] = 0;
        curR2 = -1;
        return;
    }
    long double c[MAXD], rr;
    if (circumSphere(R, c, rr)) {
        for (int d = 0; d < m; ++d) center[d] = c[d];
        curR2 = rr;
        return;
    }
    int k = (int)R.size();
    bool found = false;
    long double bestC[MAXD], bestR = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        vector<int> S;
        for (int i = 0; i < k; ++i) if (mask & (1 << i)) S.push_back(R[i]);
        long double cc[MAXD], r2;
        if (!circumSphere(S, cc, r2)) continue;
        bool ok = true;
        for (int i = 0; i < k; ++i) {
            if (dist2To(R[i], cc) > r2 + 1e-12L * (1.0L + r2)) { ok = false; break; }
        }
        if (!ok) continue;
        if (!found || r2 < bestR) {
            found = true;
            bestR = r2;
            for (int d = 0; d < m; ++d) bestC[d] = cc[d];
        }
    }
    if (!found) {
        for (int d = 0; d < m; ++d) bestC[d] = P[R[0]].x[d];
        bestR = 0;
        for (int i = 1; i < k; ++i) {
            long double d2 = dist2To(R[i], bestC);
            if (d2 > bestR) bestR = d2;
        }
        // enlarge radius around R[0] just to be feasible (should not happen)
    }
    for (int d = 0; d < m; ++d) center[d] = bestC[d];
    curR2 = bestR;
}

long double ballC[MAXD];
long double ballR2;

void dfs(int last) {
    ballFromBoundary(boundary);
    for (int d = 0; d < m; ++d) ballC[d] = center[d];
    ballR2 = curR2;
    for (int i = 0; i < last; ++i) {
        int p = orderIdx[i];
        if (ballR2 < 0 || !containsPoint(p, ballC, ballR2)) {
            if ((int)boundary.size() <= m) {
                boundary.push_back(p);
                dfs(i);
                boundary.pop_back();
            } else {
                // Innermost nested loop: replace the last boundary point.
                boundary.back() = p;
                ballFromBoundary(boundary);
                for (int d = 0; d < m; ++d) ballC[d] = center[d];
                ballR2 = curR2;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n >> m)) return 0;
    int origM = m;
    vector<Point> orig(n);
    for (int i = 0; i < n; ++i) {
        for (int d = 0; d < origM; ++d) {
            double v;
            cin >> v;
            orig[i].x[d] = v;
        }
    }
    if (n == 0) return 0;
    // Build orthonormal basis of the affine hull of all input points.
    long double base[MAXD];
    for (int d = 0; d < origM; ++d) base[d] = orig[0].x[d];
    long double basis[MAXD][MAXD];
    int dim = 0;
    for (int i = 1; i < n && dim < origM; ++i) {
        long double v[MAXD], u[MAXD];
        long double orig2 = 0;
        for (int d = 0; d < origM; ++d) { v[d] = orig[i].x[d] - base[d]; u[d] = v[d]; orig2 += v[d] * v[d]; }
        for (int t = 0; t < dim; ++t) {
            long double cf = 0;
            for (int d = 0; d < origM; ++d) cf += u[d] * basis[t][d];
            for (int d = 0; d < origM; ++d) u[d] -= cf * basis[t][d];
        }
        long double n2 = 0;
        for (int d = 0; d < origM; ++d) n2 += u[d] * u[d];
        if (n2 <= orig2 * 1e-28L + 1e-36L) continue;
        long double nrm = sqrtl(n2);
        for (int d = 0; d < origM; ++d) basis[dim][d] = u[d] / nrm;
        dim++;
    }
    m = dim;
    P.assign(n, Point());
    for (int i = 0; i < n; ++i) {
        for (int t = 0; t < dim; ++t) {
            long double v = 0;
            for (int d = 0; d < origM; ++d) v += (orig[i].x[d] - base[d]) * basis[t][d];
            P[i].x[t] = v;
        }
    }
    orderIdx.resize(n);
    for (int i = 0; i < n; ++i) orderIdx[i] = i;
    shuffle(orderIdx.begin(), orderIdx.end(), rng);
    if (dim == 0) {
        for (int d = 0; d < origM; ++d) ballC[d] = 0;
    } else {
        dfs(n);
    }
    long double outC[MAXD];
    for (int d = 0; d < origM; ++d) outC[d] = base[d];
    for (int t = 0; t < dim; ++t)
        for (int d = 0; d < origM; ++d) outC[d] += ballC[t] * basis[t][d];
    cout << fixed << setprecision(8);
    for (int d = 0; d < origM; ++d) {
        if (d) cout << ' ';
        cout << (double)outC[d];
    }
    cout << '\n';
    return 0;
}
// Time: expected O(n) for fixed m, Memory: O(n)
