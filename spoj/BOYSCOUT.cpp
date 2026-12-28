#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; };
static long long cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<Pt> p(N);
    for (int i = 0; i < N; i++) {
        double x, y; cin >> x >> y;
        p[i].x = llround(x * 100.0);
        p[i].y = llround(y * 100.0);
    }
    sort(p.begin(), p.end(), [](const Pt& a, const Pt& b) {
        if (a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    });
    int ans = 3;
    for (int pi = 0; pi < N; pi++) {
        vector<Pt> v;
        for (int j = pi + 1; j < N; j++) v.push_back(p[j]);
        int m = (int)v.size();
        if (m < 2) continue;
        Pt o = p[pi];
        sort(v.begin(), v.end(), [&](const Pt& a, const Pt& b) {
            return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x) > 0;
        });
        vector<vector<int>> dp(m, vector<int>(m, 0));
        for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) dp[i][j] = 3;
        for (int j = 0; j < m; j++) {
            for (int i = 0; i < j; i++) {
                if (!dp[i][j]) continue;
                for (int k = j + 1; k < m; k++) {
                    if (cross(v[i], v[j], v[k]) > 0) {
                        if (dp[i][j] + 1 > dp[j][k]) dp[j][k] = dp[i][j] + 1;
                    }
                }
            }
        }
        for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) ans = max(ans, dp[i][j]);
    }
    cout << ans << '\n';
    return 0;
}
