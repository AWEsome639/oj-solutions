#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<int> t(n), p(m);
    for (auto &x : t) cin >> x;
    for (auto &x : p) cin >> x;
    int best = m;
    vector<int> q(m);
    for (int i = 0; i < m; ++i) {
        for (int k = 0; k < m; ++k) q[k] = p[(i + k) % m];
        for (int j = 0; j + m <= n; ++j) {
            int mism = 0;
            for (int k = 0; k < m; ++k) {
                if (q[k] != t[j + k]) {
                    ++mism;
                    if (mism >= best) break;
                }
            }
            if (mism < best) best = mism;
            if (best == 0) { cout << 0 << '\n'; return 0; }
        }
    }
    cout << best << '\n';
    return 0;
}
// Time: O(m^2 (n-m+1)), Memory: O(n+m)
