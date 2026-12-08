// LOJ 2071 「JSOI2016」最佳团体
// 0/1 fractional programming + tree knapsack.
// feasibility(lam): exists ancestor-closed set of exactly K nodes with
//   sum(P_i - lam*S_i) >= 0.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

static const double NEG = -1e18;
int K, N;
int S[2501], P[2501], R[2501];
vector<vector<double> > dp;
vector<int> rootChildren;
double w[2501];

static bool feasible(double lam) {
    for (int i = 1; i <= N; i++) w[i] = (double)P[i] - lam * (double)S[i];
    for (int i = 0; i <= N; i++) dp[i].clear();
    for (int i = 1; i <= N; i++) {
        dp[i].resize(2);
        dp[i][0] = NEG;
        dp[i][1] = w[i];
    }
    // R_i < i, so process from N down to 1: all children already merged in.
    for (int u = N; u >= 1; u--) {
        int p = R[u];
        if (p == 0) continue;
        vector<double> &a = dp[p];
        vector<double> &b = dp[u];
        int sa = (int)a.size();       // indices 1..sa-1
        int sb = (int)b.size();       // indices 1..sb-1
        int cap = K;
        int na = min(cap, (sa - 1) + (sb - 1)) + 1;
        vector<double> c(na, NEG);
        for (int j = 1; j < sa; j++) {
            if (a[j] <= NEG / 2) continue;
            if (j < na) c[j] = max(c[j], a[j]); // skip child u
            int maxk = min(sb - 1, na - 1 - j);
            for (int k = 1; k <= maxk; k++) {
                if (b[k] <= NEG / 2) continue;
                double val = a[j] + b[k];
                if (val > c[j + k]) c[j + k] = val;
            }
        }
        a.swap(c);
    }
    // root: choose K nodes among children
    vector<double> f(K + 1, NEG);
    f[0] = 0.0;
    for (size_t ci = 0; ci < rootChildren.size(); ci++) {
        int u = rootChildren[ci];
        vector<double> &b = dp[u];
        int sb = (int)b.size();
        vector<double> g(K + 1, NEG);
        for (int j = 0; j <= K; j++) {
            if (f[j] <= NEG / 2) continue;
            if (f[j] > g[j]) g[j] = f[j];
            int maxk = min(sb - 1, K - j);
            for (int k = 1; k <= maxk; k++) {
                if (b[k] <= NEG / 2) continue;
                double val = f[j] + b[k];
                if (val > g[j + k]) g[j + k] = val;
            }
        }
        f.swap(g);
    }
    return f[K] >= 0.0;
}

int main() {
    if (scanf("%d %d", &K, &N) != 2) return 0;
    double hi = 0.0;
    for (int i = 1; i <= N; i++) {
        scanf("%d %d %d", &S[i], &P[i], &R[i]);
        if (R[i] == 0) rootChildren.push_back(i);
        double r = (double)P[i] / (double)S[i];
        if (r > hi) hi = r;
    }
    dp.resize(N + 1);
    double lo = 0.0;
    for (int it = 0; it < 50; it++) {
        double mid = (lo + hi) * 0.5;
        if (feasible(mid)) lo = mid; else hi = mid;
    }
    double ans = (lo + hi) * 0.5;
    if (ans < 0) ans = 0;
    printf("%.3f\n", ans);
    return 0;
}
