#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<vector<long long>> a(m + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) cin >> a[i][j];

    const long long NEG = LLONG_MIN / 4;
    vector<vector<long long>> f(m + 2, vector<long long>(n + 2, NEG));

    int mid = (n + 1) / 2;
    for (int d = -1; d <= 1; d++) {
        int j = mid + d;
        if (j >= 1 && j <= n) f[m][j] = a[m][j];
    }

    for (int i = m - 1; i >= 1; i--) {
        for (int j = 1; j <= n; j++) {
            long long best = NEG;
            for (int d = -1; d <= 1; d++) {
                int k = j + d;
                if (k >= 1 && k <= n && f[i + 1][k] > best) best = f[i + 1][k];
            }
            if (best > NEG / 2) f[i][j] = a[i][j] + best;
        }
    }

    long long ans = NEG;
    for (int j = 1; j <= n; j++) ans = max(ans, f[1][j]);
    cout << ans << "\n";
    return 0;
}
