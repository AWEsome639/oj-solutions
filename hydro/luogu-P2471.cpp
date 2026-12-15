#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> year(n), rain(n);
    for (int i = 0; i < n; ++i) {
        cin >> year[i] >> rain[i];
    }

    int LOG = 1;
    while ((1 << LOG) <= n) ++LOG;

    vector<vector<long long>> st(LOG, vector<long long>(n));
    for (int i = 0; i < n; ++i) st[0][i] = rain[i];

    for (int k = 1; k < LOG; ++k) {
        for (int i = 0; i + (1 << k) <= n; ++i) {
            st[k][i] = max(st[k - 1][i],
                           st[k - 1][i + (1 << (k - 1))]);
        }
    }

    vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        lg[i] = lg[i / 2] + 1;
    }

    auto rangeMax = [&](int l, int r) -> long long {
        int len = r - l + 1;
        int k = lg[len];
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    };

    int m;
    cin >> m;

    while (m--) {
        long long a, b;
        cin >> a >> b;

        int p = lower_bound(year.begin(), year.end(), a) - year.begin();
        int q = lower_bound(year.begin(), year.end(), b) - year.begin();

        bool hasA = (p < n && year[p] == a);
        bool hasB = (q < n && year[q] == b);

        if (hasA && hasB) {
            if (rain[q] > rain[p]) {
                cout << "false\n";
                continue;
            }

            if (q - p > 1) {
                long long mx = rangeMax(p + 1, q - 1);
                if (mx >= rain[q]) {
                    cout << "false\n";
                    continue;
                }
            }

            if ((long long)q - p == b - a) {
                cout << "true\n";
            } else {
                cout << "maybe\n";
            }
        } else if (!hasA && hasB) {
            if (p <= q - 1) {
                long long mx = rangeMax(p, q - 1);
                if (mx >= rain[q]) {
                    cout << "false\n";
                    continue;
                }
            }
            cout << "maybe\n";
        } else if (hasA && !hasB) {
            if (p + 1 <= q - 1) {
                long long mx = rangeMax(p + 1, q - 1);
                if (mx >= rain[p]) {
                    cout << "false\n";
                    continue;
                }
            }
            cout << "maybe\n";
        } else {
            cout << "maybe\n";
        }
    }

    return 0;
}
