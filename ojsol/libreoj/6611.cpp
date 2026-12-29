#include <bits/stdc++.h>
using namespace std;

// LOJ #6611 timeline destruction, interval DP
// dp[l][r][i][j]: delete interval [l,r], borrow later point i for z_i,
// j is the point whose left block must be cleared before deleting it.
// cost: (a[l-1]-x[k])^2 + (a[k]-y[r+1])^2 + (a[r+1]-z[i])^2

const int N = 65;
int n;
long long a[N], x[N], y[N], z[N];
long long dp[N][N][N][N];

inline long long sq(long long v) { return v * v; }

inline long long calc(int l, int r, int i, int k) {
    return sq(a[l - 1] - x[k]) + sq(a[k] - y[r + 1]) + sq(a[r + 1] - z[i]);
}

inline long long g(int l, int r, int i, int j) {
    if (l > r) return 0;
    return dp[l][r][i][j];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> x[i];
    for (int i = 1; i <= n; ++i) cin >> y[i];
    for (int i = 1; i <= n; ++i) cin >> z[i];

    for (int i = 1; i <= n; ++i) {
        for (int j = i + 2; j <= n + 2; ++j) {
            dp[i][i][j][i] = calc(i, i, j, i);
            dp[i][i][j][i + 1] = calc(i, i, j, i);
        }
    }

    for (int len = 2; len <= n; ++len) {
        for (int l = 1; l + len - 1 <= n; ++l) {
            int r = l + len - 1;
            for (int i = r + 2; i <= n + 2; ++i) {
                for (int j = l; j <= r; ++j) {
                    for (int k = j; k <= r; ++k) {
                        for (int p = k + 1; p <= r + 1; ++p) {
                            long long cand = g(l, k - 1, p, j) + g(k + 1, r, i, p) + calc(l, r, i, k);
                            if (cand > dp[l][r][i][j]) dp[l][r][i][j] = cand;
                        }
                    }
                }
                for (int k = l; k <= r; ++k) {
                    for (int p = k + 1; p <= r + 1; ++p) {
                        long long cand = g(l, k - 1, p, k) + g(k + 1, r, i, p) + calc(l, r, i, k);
                        if (cand > dp[l][r][i][r + 1]) dp[l][r][i][r + 1] = cand;
                    }
                }
            }
        }
    }

    long long ans = 0;
    for (int i = 0; i <= n + 2; ++i) {
        for (int j = 0; j <= n + 2; ++j) {
            ans = max(ans, dp[1][n][i][j]);
        }
    }
    cout << ans << '\n';
    return 0;
}
