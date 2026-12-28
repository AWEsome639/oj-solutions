#include <bits/stdc++.h>
using namespace std;
struct Pt { double x, y; };
static double dist(const Pt& a, const Pt& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    int caseNo = 0;
    while (cin >> n) {
        if (n == 0) break;
        vector<array<Pt,2>> seg(n);
        double total = 0;
        for (int i = 0; i < n; i++) {
            cin >> seg[i][0].x >> seg[i][0].y >> seg[i][1].x >> seg[i][1].y;
            total += dist(seg[i][0], seg[i][1]);
        }
        int full = (1 << n);
        int SZ = full * n * 2;
        const double INF = 1e100;
        vector<double> dp(SZ, INF);
        auto idx = [&](int mask, int i, int e) { return (mask * n + i) * 2 + e; };
        for (int i = 0; i < n; i++) {
            dp[idx(1 << i, i, 0)] = 0.0;
            dp[idx(1 << i, i, 1)] = 0.0;
        }
        for (int mask = 1; mask < full; mask++) {
            for (int i = 0; i < n; i++) {
                if (!(mask & (1 << i))) continue;
                for (int e = 0; e < 2; e++) {
                    double cur = dp[idx(mask, i, e)];
                    if (cur >= INF / 2) continue;
                    for (int j = 0; j < n; j++) {
                        if (mask & (1 << j)) continue;
                        int nmask = mask | (1 << j);
                        for (int st = 0; st < 2; st++) {
                            int en = 1 - st;
                            double nd = cur + dist(seg[i][e], seg[j][st]);
                            double &ref = dp[idx(nmask, j, en)];
                            if (nd < ref) ref = nd;
                        }
                    }
                }
            }
        }
        double best = INF;
        int all = full - 1;
        for (int i = 0; i < n; i++)
            for (int e = 0; e < 2; e++)
                best = min(best, dp[idx(all, i, e)]);
        cout << "Case " << (++caseNo) << ": " << fixed << setprecision(5) << (total + best) << '\n';
    }
    return 0;
}
