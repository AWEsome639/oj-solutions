#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int s, n, m;
    cin >> s >> n >> m;

    vector<vector<int>> a(n, vector<int>(s));
    for (int p = 0; p < s; ++p) {
        for (int i = 0; i < n; ++i) {
            cin >> a[i][p];
        }
    }

    vector<int> dp(m + 1, 0);

    for (int i = 0; i < n; ++i) {
        sort(a[i].begin(), a[i].end());

        vector<pair<int, int>> options;
        for (int k = s - 1; k >= 0; --k) {
            if (k + 1 < s && a[i][k] == a[i][k + 1]) {
                continue;
            }

            int cost = 2 * a[i][k] + 1;
            if (cost > m) {
                continue;
            }

            int value = (i + 1) * (k + 1);
            options.push_back(make_pair(cost, value));
        }

        vector<int> next = dp;

        for (size_t t = 0; t < options.size(); ++t) {
            int cost = options[t].first;
            int value = options[t].second;

            for (int j = m; j >= cost; --j) {
                int cand = dp[j - cost] + value;
                if (cand > next[j]) {
                    next[j] = cand;
                }
            }
        }

        dp.swap(next);
    }

    cout << dp[m] << '\n';
    return 0;
}
