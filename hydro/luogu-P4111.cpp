#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000000LL;

long long detMod(vector<vector<long long> > a, int n) {
    if (n == 0) return 1 % MOD;
    long long det = 1;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            while (a[j][i] != 0) {
                long long t = a[i][i] / a[j][i];
                for (int k = i; k < n; ++k) {
                    a[i][k] = (a[i][k] - t * a[j][k]) % MOD;
                    if (a[i][k] < 0) a[i][k] += MOD;
                }
                swap(a[i], a[j]);
                det = (MOD - det) % MOD;
            }
        }
        det = det * a[i][i] % MOD;
    }
    return det;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<string> grid(n);
    for (int i = 0; i < n; ++i) cin >> grid[i];

    vector<vector<int> > id(n, vector<int>(m, -1));
    int rooms = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (grid[i][j] == '.') id[i][j] = rooms++;

    if (rooms <= 1) {
        cout << 1 % MOD << '\n';
        return 0;
    }

    int sz = rooms - 1;
    vector<vector<long long> > lap(sz, vector<long long>(sz, 0));
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int u = id[i][j];
            if (u < 0) continue;

            for (int d = 0; d < 4; ++d) {
                int ni = i + dx[d], nj = j + dy[d];
                if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;

                int v = id[ni][nj];
                if (v < 0) continue;

                if (u < sz) {
                    lap[u][u] = (lap[u][u] + 1) % MOD;
                }
                if (u < sz && v < sz) {
                    lap[u][v] = (lap[u][v] + MOD - 1) % MOD;
                }
            }
        }
    }

    cout << detMod(lap, sz) % MOD << '\n';
    return 0;
}
