#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; };
long long cross(const Pt& a, const Pt& b) { return a.x * b.y - a.y * b.x; }
Pt sub(const Pt& a, const Pt& b) { return (Pt){a.x - b.x, a.y - b.y}; }
int main() {
    int N;
    if (!(cin >> N)) return 0;
    vector<Pt> p(N);
    for (int i = 0; i < N; i++) cin >> p[i].x >> p[i].y;
    sort(p.begin(), p.end(), [](const Pt& a, const Pt& b) {
        long long cr = cross(a, b);
        if (cr != 0) return cr > 0;
        return a.x * a.x + a.y * a.y < b.x * b.x + b.y * b.y;
    });
    vector<vector<int> > dp(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (cross(p[i], p[j]) > 0) dp[i][j] = 2;
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < j; i++) {
            if (dp[i][j] == 0) continue;
            Pt v1 = sub(p[j], p[i]);
            for (int k = j + 1; k < N; k++) {
                if (cross(p[j], p[k]) <= 0) continue;
                Pt v2 = sub(p[k], p[j]);
                if (cross(v1, v2) > 0) {
                    if (dp[j][k] < dp[i][j] + 1) dp[j][k] = dp[i][j] + 1;
                }
            }
        }
    }
    int best = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (dp[i][j] > best) best = dp[i][j];
    // fallback: smallest valid polygon is triangle origin + 2 non-collinear points
    if (best == 0) {
        // check any pair with distinct angle
        bool ok = false;
        for (int i = 0; i < N && !ok; i++)
            for (int j = i + 1; j < N && !ok; j++)
                if (cross(p[i], p[j]) != 0) ok = true;
        best = ok ? 2 : 0;
    }
    cout << best + 1 << "\n";
    return 0;
}
