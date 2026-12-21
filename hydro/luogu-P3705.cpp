#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;
const double INF = 1e100;

int n;
int a[105][105], b[105][105];
double w[105][105];
double lx[105], ly[105];
int match[105];
bool vx[105], vy[105];

bool dfs(int u) {
    vx[u] = true;
    for (int v = 1; v <= n; ++v) {
        if (!vy[v] && fabs(lx[u] + ly[v] - w[u][v]) < EPS) {
            vy[v] = true;
            if (match[v] == -1 || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        }
    }
    return false;
}

double hungarian() {
    for (int i = 1; i <= n; ++i) {
        lx[i] = -INF;
        ly[i] = 0;
        for (int j = 1; j <= n; ++j) {
            lx[i] = max(lx[i], w[i][j]);
        }
    }
    memset(match, -1, sizeof(match));
    for (int u = 1; u <= n; ++u) {
        while (true) {
            memset(vx, 0, sizeof(vx));
            memset(vy, 0, sizeof(vy));
            if (dfs(u)) break;
            double delta = INF;
            for (int i = 1; i <= n; ++i) {
                if (vx[i]) {
                    for (int j = 1; j <= n; ++j) {
                        if (!vy[j]) {
                            delta = min(delta, lx[i] + ly[j] - w[i][j]);
                        }
                    }
                }
            }
            if (delta == INF) return -INF;
            for (int i = 1; i <= n; ++i) {
                if (vx[i]) lx[i] -= delta;
                if (vy[i]) ly[i] += delta;
            }
        }
    }
    double res = 0;
    for (int j = 1; j <= n; ++j) {
        if (match[j] != -1) {
            res += w[match[j]][j];
        }
    }
    return res;
}

double calc(double x) {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            w[i][j] = a[i][j] - x * b[i][j];
        }
    }
    return hungarian();
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            scanf("%d", &b[i][j]);
        }
    }
    double lo = 0.0, hi = 10000.0;
    for (int iter = 0; iter < 60; ++iter) {
        double mid = (lo + hi) / 2.0;
        if (calc(mid) >= 0.0) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    printf("%.6f\n", lo);
    return 0;
}
