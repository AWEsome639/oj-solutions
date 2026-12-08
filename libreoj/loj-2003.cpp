// LOJ 2003 「SDOI2017」新生舞会
// 最大化 C = sum a / sum b，二分 C，判定存在完美匹配使 sum(a - C*b) >= 0 -> KM(Hungarian)
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>

static int n;
static double A_[105][105], B_[105][105];
static double W[105][105];
static double U[105], V[105], MINV[105];
static int P_[105], WAY[105];
static char USED[105];

// min-cost perfect matching on n x n (W 1-indexed)
static double hungarian() {
    for (int i = 0; i <= n; i++) { U[i] = 0; V[i] = 0; P_[i] = 0; WAY[i] = 0; }
    for (int i = 1; i <= n; i++) {
        P_[0] = i;
        int j0 = 0;
        for (int j = 0; j <= n; j++) { MINV[j] = 1e100; USED[j] = 0; }
        do {
            USED[j0] = 1;
            int i0 = P_[j0], j1 = 0;
            double delta = 1e100;
            const double *wrow = W[i0];
            double ui0 = U[i0];
            for (int j = 1; j <= n; j++) {
                if (USED[j]) continue;
                double cur = wrow[j] - ui0 - V[j];
                if (cur < MINV[j]) { MINV[j] = cur; WAY[j] = j0; }
                if (MINV[j] < delta) { delta = MINV[j]; j1 = j; }
            }
            for (int j = 0; j <= n; j++) {
                if (USED[j]) { U[P_[j]] += delta; V[j] -= delta; }
                else MINV[j] -= delta;
            }
            j0 = j1;
        } while (P_[j0] != 0);
        do { int j1 = WAY[j0]; P_[j0] = P_[j1]; j0 = j1; } while (j0);
    }
    double res = 0;
    for (int j = 1; j <= n; j++) res += W[P_[j]][j];
    return res;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) scanf("%lf", &A_[i][j]);
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) scanf("%lf", &B_[i][j]);
    double lo = 0.0, hi = 10000.0;
    for (int it = 0; it < 50; it++) {
        double mid = (lo + hi) * 0.5;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) W[i][j] = mid * B_[i][j] - A_[i][j];
        double c = hungarian();
        if (c <= 0.0) lo = mid; else hi = mid;
    }
    printf("%.6f\n", lo);
    return 0;
}
