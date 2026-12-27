#include <bits/stdc++.h>
using namespace std;

int main() {
    int m = 0, n = 0;
    if (!(cin >> m >> n)) return 0;
    if (m < 0) m = 0;
    if (n < 0) n = 0;

    vector<string> g(static_cast<size_t>(m));
    for (int i = 0; i < m; ++i) {
        string s;
        if (!(cin >> s)) s = string();
        // pad if the line is shorter than expected (defensive)
        if (static_cast<int>(s.size()) < n) s.resize(static_cast<size_t>(n), '1');
        g[static_cast<size_t>(i)] = s;
    }

    // A cell is damaged if it is '0'; anything else is treated as intact.
    auto isZero = [&](int i, int j) -> bool {
        if (i < 0 || i >= m || j < 0 || j >= n) return false;
        return g[static_cast<size_t>(i)][static_cast<size_t>(j)] == '0';
    };

    vector<long long> cnt(static_cast<size_t>(m) + 1, 0);

    // Each column is independent: every maximal vertical run of '0' cells
    // needs exactly one block whose height equals the run length.
    for (int j = 0; j < n; ++j) {
        int i = 0;
        while (i < m) {
            if (isZero(i, j)) {
                int k = i;
                while (k < m && isZero(k, j)) ++k;
                int len = k - i;
                if (len >= 1 && len <= m) cnt[static_cast<size_t>(len)] += 1;
                i = k;
            } else {
                ++i;
            }
        }
    }

    for (int k = 1; k <= m; ++k) {
        if (cnt[static_cast<size_t>(k)] > 0) {
            cout << k << ' ' << cnt[static_cast<size_t>(k)] << '\n';
        }
    }
    return 0;
}
