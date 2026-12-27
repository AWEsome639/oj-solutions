#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L, D, N;
    while (cin >> L >> D >> N) {
        vector<pair<long double, long double>> iv;
        iv.reserve(N);
        for (int i = 0; i < N; ++i) {
            long double x, y;
            cin >> x >> y;
            long double dy2 = (long double)D * D - y * y;
            if (dy2 < 0) dy2 = 0;
            long double dx = sqrtl(dy2);
            long double l = max((long double)0, x - dx);
            long double r = min((long double)L, x + dx);
            iv.push_back({l, r});
        }
        sort(iv.begin(), iv.end(), [](const auto &a, const auto &b) {
            return a.second < b.second;
        });
        int cnt = 0;
        long double last = -1e30L;
        for (auto &p : iv) {
            if (last + 1e-12L < p.first) {
                ++cnt;
                last = p.second;
            }
        }
        cout << cnt << '\n';
    }
    return 0;
}
