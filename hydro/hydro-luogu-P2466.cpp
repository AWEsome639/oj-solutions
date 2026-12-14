#include <bits/stdc++.h>
using namespace std;

struct Egg {
    long long x, y, v;
    int id; /* -1 marks the start point */
};

static bool cmpEgg(const Egg &a, const Egg &b) { return a.x < b.x; }

static long long dp[1005][1005][2];
static const long long INF = 4000000000000000000LL;

int main() {
    int n;
    long long x0;
    if (scanf("%d %lld", &n, &x0) != 2) return 0;

    vector<Egg> e(n + 1);
    for (int i = 0; i < n; ++i) scanf("%lld", &e[i].x);
    for (int i = 0; i < n; ++i) scanf("%lld", &e[i].y);
    for (int i = 0; i < n; ++i) scanf("%lld", &e[i].v);
    for (int i = 0; i < n; ++i) e[i].id = i;

    e[n].x = x0; e[n].y = 0; e[n].v = 0; e[n].id = -1;

    sort(e.begin(), e.end(), cmpEgg);

    int m = n + 1;
    int start = 0;
    for (int i = 0; i < m; ++i) if (e[i].id == -1) { start = i; break; }

    /* prefix sums of velocities, total velocity, total initial height */
    vector<long long> pre(m + 1, 0);
    long long totalV = 0, sumY = 0;
    for (int i = 0; i < m; ++i) {
        pre[i + 1] = pre[i] + e[i].v;
        totalV += e[i].v;
        sumY += e[i].y;
    }

    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) { dp[i][j][0] = INF; dp[i][j][1] = INF; }
    dp[start][start][0] = 0;
    dp[start][start][1] = 0;

    for (int len = 1; len <= m; ++len) {
        for (int l = 0; l + len - 1 < m; ++l) {
            int r = l + len - 1;
            /* velocity still falling while the boat moves */
            long long rest = totalV - (pre[r + 1] - pre[l]);
            for (int side = 0; side < 2; ++side) {
                long long cur = dp[l][r][side];
                if (cur >= INF) continue;
                long long pos = (side == 0) ? e[l].x : e[r].x;

                if (l > 0) {
                    long long nd = cur + (pos - e[l - 1].x) * rest;
                    if (nd < dp[l - 1][r][0]) dp[l - 1][r][0] = nd;
                }
                if (r + 1 < m) {
                    long long nd = cur + (e[r + 1].x - pos) * rest;
                    if (nd < dp[l][r + 1][1]) dp[l][r + 1][1] = nd;
                }
            }
        }
    }

    long long best = min(dp[0][m - 1][0], dp[0][m - 1][1]);
    long long val = sumY - best; /* score in thousandths */

    if (val < 0) { putchar('-'); val = -val; }
    printf("%lld.%03lld\n", val / 1000, val % 1000);
    return 0;
}
