#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; };
static long long cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int main() {
    ios::sync_with_stdio(false);
    int T; cin >> T;
    const int MOD = 1234567;
    while (T--) {
        int n; cin >> n;
        vector<Pt> p(n);
        for (int i = 0; i < n; i++) cin >> p[i].x >> p[i].y;
        sort(p.begin(), p.end(), [](const Pt& a, const Pt& b) {
            return a.x != b.x ? a.x < b.x : a.y < b.y;
        });
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            vector<Pt> q(p.begin() + i + 1, p.end());
            const Pt base = p[i];
            sort(q.begin(), q.end(), [&](const Pt& a, const Pt& b) {
                long long cr = (a.x - base.x) * (b.y - base.y) - (a.y - base.y) * (b.x - base.x);
                return cr > 0;
            });
            int m = (int)q.size();
            if (m < 2) continue;
            vector<vector<int>> dp(m, vector<int>(m, 0));
            for (int b = 0; b < m; b++) {
                for (int c = b + 1; c < m; c++) {
                    long long total = 0;
                    if (cross(base, q[b], q[c]) > 0) total = 1;
                    for (int a = 0; a < b; a++) {
                        if (dp[a][b] && cross(q[a], q[b], q[c]) > 0) total += dp[a][b];
                    }
                    dp[b][c] = (int)(total % MOD);
                    if (dp[b][c] && cross(q[b], q[c], base) > 0) {
                        ans += dp[b][c];
                        if (ans >= (long long)MOD * MOD) ans %= MOD;
                    }
                }
            }
        }
        cout << (ans % MOD) << '\n';
    }
    return 0;
}
