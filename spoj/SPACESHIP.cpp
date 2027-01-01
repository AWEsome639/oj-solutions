#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    long long sx, sy, sz;
    cin >> sx >> sy >> sz;
    int M;
    cin >> M;

    vector<long long> x(M), y(M), z(M), mm(M), kk(M), cc(M);
    for (int i = 0; i < M; i++) {
        cin >> x[i] >> y[i] >> z[i];
        cin >> mm[i] >> kk[i] >> cc[i];
    }

    int full = 1 << M;
    vector<long long> sm(full, 0), sk(full, 0), sc(full, 0);
    for (int mask = 0; mask < full; mask++) {
        for (int i = 0; i < M; i++) {
            if (mask >> i & 1) {
                sm[mask] += mm[i];
                sk[mask] += kk[i];
                sc[mask] += cc[i];
            }
        }
    }

    auto dist = [&](int i, int j) {
        long long dx = x[i] - x[j], dy = y[i] - y[j], dz = z[i] - z[j];
        return dx * dx + dy * dy + dz * dz;
    };

    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> dp(full, vector<long long>(M, INF));
    for (int i = 0; i < M; i++) {
        long long dx = x[i] - sx, dy = y[i] - sy, dz = z[i] - sz;
        dp[1 << i][i] = dx * dx + dy * dy + dz * dz;
    }

    auto ok = [&](int mask) {
        return sm[mask] >= N && sk[mask] >= N && sc[mask] >= N;
    };

    long long ans = INF;
    for (int mask = 1; mask < full; mask++) {
        for (int j = 0; j < M; j++) {
            if (!(mask >> j & 1) || dp[mask][j] >= INF) continue;
            if (ok(mask)) {
                ans = min(ans, dp[mask][j]);
                continue;
            }
            for (int nxt = 0; nxt < M; nxt++) {
                if (mask >> nxt & 1) continue;
                int nm = mask | (1 << nxt);
                dp[nm][nxt] = min(dp[nm][nxt], dp[mask][j] + dist(j, nxt));
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
