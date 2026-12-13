#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Duplicate the circle into a line of length 2 * n.
    int m = 2 * n;
    vector<long long> pref(m + 1, 0);
    for (int i = 0; i < m; ++i) {
        pref[i + 1] = pref[i] + a[i % n];
    }

    vector<vector<long long>> dpMin(m, vector<long long>(m, 0));
    vector<vector<long long>> dpMax(m, vector<long long>(m, 0));
    const long long INF = (1LL << 62);

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len <= m; ++i) {
            int j = i + len - 1;
            long long sum = pref[j + 1] - pref[i];
            long long bestMin = INF;
            long long bestMax = 0;

            for (int k = i; k < j; ++k) {
                bestMin = min(bestMin, dpMin[i][k] + dpMin[k + 1][j]);
                bestMax = max(bestMax, dpMax[i][k] + dpMax[k + 1][j]);
            }

            dpMin[i][j] = bestMin + sum;
            dpMax[i][j] = bestMax + sum;
        }
    }

    long long ansMin = INF;
    long long ansMax = 0;

    for (int i = 0; i < n; ++i) {
        ansMin = min(ansMin, dpMin[i][i + n - 1]);
        ansMax = max(ansMax, dpMax[i][i + n - 1]);
    }

    cout << ansMin << '\n';
    cout << ansMax << '\n';

    return 0;
}
