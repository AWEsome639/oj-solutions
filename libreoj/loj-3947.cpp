#include <bits/stdc++.h>
using namespace std;

int n;
double x[1005], y[1005];
int v[1005];
double dp[1005][1005][2];
int par[1005][1005][2];

double dist(int a, int b) {
    double dx = x[a] - x[b], dy = y[a] - y[b];
    return sqrt(dx * dx + dy * dy);
}

int main() {
    scanf("%d", &n);
    int k = 1;
    for (int i = 1; i <= n; ++i) {
        scanf("%lf %lf", &x[i], &y[i]);
        if (y[i] > y[k] + 1e-12 || (fabs(y[i] - y[k]) < 1e-12 && i < k)) k = i;
    }
    // cyclic order starting at k: k, k+1, ..., n, 1, ..., k-1
    int p = 0;
    for (int i = k; i <= n; ++i) v[p++] = i;
    for (int i = 1; i < k; ++i) v[p++] = i;

    const double INF = 1e18;
    for (int l = 0; l < n; ++l)
        for (int r = 0; r < n; ++r)
            dp[l][r][0] = dp[l][r][1] = INF;
    dp[0][0][0] = dp[0][0][1] = 0;

    for (int len = 1; len < n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            // extend left: new interval [l-1, r], end at l-1
            if (l > 0) {
                double o1 = dp[l][r][0] + dist(v[l], v[l - 1]);
                double o2 = dp[l][r][1] + dist(v[r], v[l - 1]);
                if (o1 < dp[l - 1][r][0]) { dp[l - 1][r][0] = o1; par[l - 1][r][0] = 0; }
                if (o2 < dp[l - 1][r][0]) { dp[l - 1][r][0] = o2; par[l - 1][r][0] = 1; }
            }
            // extend right: new interval [l, r+1], end at r+1
            if (r + 1 < n) {
                double o1 = dp[l][r][0] + dist(v[l], v[r + 1]);
                double o2 = dp[l][r][1] + dist(v[r], v[r + 1]);
                if (o1 < dp[l][r + 1][1]) { dp[l][r + 1][1] = o1; par[l][r + 1][1] = 0; }
                if (o2 < dp[l][r + 1][1]) { dp[l][r + 1][1] = o2; par[l][r + 1][1] = 1; }
            }
        }
    }

    int side = (dp[0][n - 1][0] < dp[0][n - 1][1]) ? 0 : 1;
    vector<int> path;
    int l = 0, r = n - 1;
    while (l < r) {
        path.push_back(v[side ? r : l]);
        int ps = par[l][r][side];
        if (side == 0) { --l; } else { --r; }
        side = ps;
    }
    path.push_back(v[0]);
    reverse(path.begin(), path.end());
    for (int i = 0; i < n; ++i) printf("%d%c", path[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
// Time: O(n^2), Memory: O(n^2)
