#include <bits/stdc++.h>
using namespace std;
typedef double ld;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, K;
    cin >> n >> K;
    vector<ld> a(n);
    ld lo = 1e18, hi = -1e18;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        lo = min(lo, a[i]);
        hi = max(hi, a[i]);
    }
    auto check = [&](ld x) -> bool {
        vector<ld> p(n + 1, 0.0);
        for (int i = 0; i < n; ++i) p[i + 1] = p[i] + (a[i] - x);
        ld minp = p[0];
        for (int j = K; j <= n; ++j) {
            if (p[j] - minp >= -1e-9) return true;
            minp = min(minp, p[j - K + 1]);
        }
        return false;
    };
    for (int it = 0; it < 60; ++it) {
        ld mid = (lo + hi) / 2;
        if (check(mid)) lo = mid; else hi = mid;
    }
    cout << fixed << setprecision(6) << lo << "\n";
    return 0;
}
// Time: O(n log(range/eps)), Memory: O(n)
