#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> xs(n), ys(n);
        vector<pair<long long, long long>> pts(n);
        for (int i = 0; i < n; ++i) {
            cin >> xs[i] >> ys[i];
            pts[i] = {xs[i], ys[i]};
        }

        vector<long long> sx = xs, sy = ys;
        sort(sx.begin(), sx.end());
        sort(sy.begin(), sy.end());

        vector<long long> prefX(n + 1, 0), prefY(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefX[i + 1] = prefX[i] + sx[i];
            prefY[i + 1] = prefY[i] + sy[i];
        }

        auto costX = [&](long long X) -> long long {
            int idx = lower_bound(sx.begin(), sx.end(), X) - sx.begin();
            long long left = X * idx - prefX[idx];
            long long right = (prefX[n] - prefX[idx]) - X * (n - idx);
            return left + right;
        };

        auto costY = [&](long long Y) -> long long {
            int idx = lower_bound(sy.begin(), sy.end(), Y) - sy.begin();
            long long left = Y * idx - prefY[idx];
            long long right = (prefY[n] - prefY[idx]) - Y * (n - idx);
            return left + right;
        };

        long long ans = LLONG_MAX;
        for (int i = 0; i < n; ++i) {
            long long cur = costX(pts[i].first) + costY(pts[i].second);
            if (cur < ans) ans = cur;
        }

        cout << ans << '\n';
    }

    return 0;
}
