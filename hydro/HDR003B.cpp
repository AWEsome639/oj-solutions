#include <bits/stdc++.h>
using namespace std;

void solve() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;

        if ((n * m) % k != 0) {
            cout << "NO" << endl;
            continue;
        }

        cout << "YES" << endl;
        int color = 1;
        vector<vector<int>> grid(n, vector<int>(m));
        int cells = 0;

        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                for (int j = 0; j < m; ++j) {
                    grid[i][j] = color;
                    cells++;
                    if (cells == k) {
                        cells = 0;
                        color++;
                    }
                }
            } else {
                for (int j = m - 1; j >= 0; --j) {
                    grid[i][j] = color;
                    cells++;
                    if (cells == k) {
                        cells = 0;
                        color++;
                    }
                }
            }
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                cout << grid[i][j] << " ";
            }
            cout << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
