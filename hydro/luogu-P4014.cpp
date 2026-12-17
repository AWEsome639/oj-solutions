#include <bits/stdc++.h>
using namespace std;

static long long hungarian(const vector<vector<long long>>& a, int n) {
    const long long INF = (long long)4e18;
    vector<long long> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(n + 1, INF);
        vector<char> used(n + 1, 0);

        do {
            used[j0] = 1;
            int i0 = p[j0];
            long long delta = INF;
            int j1 = -1;

            for (int j = 1; j <= n; ++j) {
                if (!used[j]) {
                    long long cur = a[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }

            for (int j = 0; j <= n; ++j) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }

            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    long long result = 0;
    for (int j = 1; j <= n; ++j) {
        result += a[p[j]][j];
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<long long>> c(n + 1, vector<long long>(n + 1));

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> c[i][j];
        }
    }

    long long minimum_cost = hungarian(c, n);

    vector<vector<long long>> neg(n + 1, vector<long long>(n + 1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            neg[i][j] = -c[i][j];
        }
    }

    long long maximum_cost = -hungarian(neg, n);

    cout << minimum_cost << '\n';
    cout << maximum_cost << '\n';

    return 0;
}
