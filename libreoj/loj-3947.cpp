#include <bits/stdc++.h>
using namespace std;

static int n;
static long double x[1005], y[1005], dmat[1005][1005];
static long double dp[1005][1005][2];
static signed char par[1005][1005][2];
static int v[1005];

int main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%Lf %Lf", &x[i], &y[i]);
    // highest vertex, ties broken by smallest index
    int k = 1;
    for (int i = 2; i <= n; ++i) {
        if (y[i] > y[k] + 1e-12 || (fabs(y[i] - y[k]) <= 1e-12 && i < k)) k = i;
    }
    // cyclic order starting at k (counter-clockwise as given)
    int p = 0;
    for (int i = k; i <= n; ++i) v[p++] = i;
    for (int i = 1; i < k; ++i) v[p++] = i;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            long double dx = x[v[i]] - x[v[j]], dy = y[v[i]] - y[v[j]];
            dmat[i][j] = sqrt(dx * dx + dy * dy);
        }

    const long double INF = 1e100L;
    for (int a = 0; a < n; ++a)
        for (int b = 0; a + b < n; ++b) {
            dp[a][b][0] = dp[a][b][1] = INF;
            par[a][b][0] = par[a][b][1] = 0;
        }
    dp[0][0][0] = dp[0][0][1] = 0.0L;

    // (a,b,side): a vertices taken from the left end v[n-1],v[n-2],...
    //             b vertices taken from the right end v[1],v[2],...
    // side 0 = currently at v[(n-a)%n], side 1 = currently at v[b]
    for (int len = 0; len < n - 1; ++len) {
        for (int a = 0; a <= len; ++a) {
            int b = len - a;
            int idxL = (n - a) % n, idxR = b;
            for (int side = 0; side < 2; ++side) {
                long double cur = dp[a][b][side];
                if (cur >= INF / 2) continue;
                if (a + 1 < n) {
                    int ni = (n - (a + 1)) % n;
                    int from = side ? idxR : idxL;
                    long double cand = cur + dmat[from][ni];
                    if (cand < dp[a + 1][b][0]) {
                        dp[a + 1][b][0] = cand;
                        par[a + 1][b][0] = (signed char)side;
                    }
                }
                if (b + 1 < n) {
                    int ni = b + 1;
                    int from = side ? idxR : idxL;
                    long double cand = cur + dmat[from][ni];
                    if (cand < dp[a][b + 1][1]) {
                        dp[a][b + 1][1] = cand;
                        par[a][b + 1][1] = (signed char)side;
                    }
                }
            }
        }
    }

    long double best = INF;
    int ba = n - 1, bs = 0;
    for (int a = 0; a < n; ++a) {
        int b = n - 1 - a;
        for (int side = 0; side < 2; ++side) {
            if (dp[a][b][side] < best) {
                best = dp[a][b][side];
                ba = a;
                bs = side;
            }
        }
    }
    vector<int> path;
    int a = ba, b = n - 1 - ba, side = bs;
    while (a > 0 || b > 0) {
        int idx = (side == 0) ? ((n - a) % n) : b;
        path.push_back(v[idx]);
        int ps = par[a][b][side];
        if (side == 0) --a; else --b;
        side = ps;
    }
    path.push_back(v[0]);
    reverse(path.begin(), path.end());
    for (int i = 0; i < n; ++i) printf("%d%c", path[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
