#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; };
static long long cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<Pt> p(N);
    for (int i = 0; i < N; i++) cin >> p[i].x >> p[i].y;
    if (K < 3 || K > N) { cout << 0 << '\n'; return 0; }
    sort(p.begin(), p.end(), [](const Pt& a, const Pt& b) {
        if (a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    });
    const long long INF = (long long)4e18;
    long long bestSum = INF;
    for (int pi = 0; pi < N; pi++) {
        vector<Pt> v;
        for (int j = pi + 1; j < N; j++) v.push_back(p[j]);
        int m = (int)v.size();
        if (m < K - 1) continue;
        Pt o = p[pi];
        sort(v.begin(), v.end(), [&](const Pt& a, const Pt& b) {
            return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x) > 0;
        });
        // dp[i][j] for current chain length ending with v[i], v[j] (i<j)
        vector<vector<long long>> prev(m, vector<long long>(m, INF));
        for (int i = 0; i < m; i++) {
            for (int j = i + 1; j < m; j++) {
                long long ar = (v[i].x - o.x) * (v[j].y - o.y) - (v[i].y - o.y) * (v[j].x - o.x);
                if (ar > 0) prev[i][j] = ar;
            }
        }
        if (K - 1 == 2) {
            for (int i = 0; i < m; i++)
                for (int j = i + 1; j < m; j++)
                    if (prev[i][j] < bestSum) bestSum = prev[i][j];
        } else {
            for (int t = 3; t <= K - 1; t++) {
                vector<vector<long long>> cur(m, vector<long long>(m, INF));
                for (int j = 0; j < m; j++) {
                    for (int k = j + 1; k < m; k++) {
                        long long add = (v[j].x - o.x) * (v[k].y - o.y) - (v[j].y - o.y) * (v[k].x - o.x);
                        if (add <= 0) continue;
                        long long best = INF;
                        for (int i = 0; i < j; i++) {
                            if (prev[i][j] >= INF) continue;
                            if (cross(v[i], v[j], v[k]) > 0) {
                                if (prev[i][j] < best) best = prev[i][j];
                            }
                        }
                        if (best < INF) cur[j][k] = best + add;
                    }
                }
                prev.swap(cur);
            }
            for (int i = 0; i < m; i++)
                for (int j = i + 1; j < m; j++)
                    if (prev[i][j] < bestSum) bestSum = prev[i][j];
        }
    }
    if (bestSum >= INF) cout << 0 << '\n';
    else cout << (bestSum / 2) << '\n';
    return 0;
}
