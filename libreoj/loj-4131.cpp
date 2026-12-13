#include <bits/stdc++.h>
using namespace std;

const long long INF = (long long)4e18;

int main() {
    int n, k, m;
    scanf("%d %d %d", &n, &k, &m);
    vector<vector<pair<int, long long>>> beans(k + 1);
    for (int i = 0; i < n; i++) {
        int c, w;
        long long co;
        scanf("%d %d %lld", &c, &w, &co);
        beans[c].push_back({w, co});
    }

    vector<long long> dp(m, INF);
    dp[0] = 0;
    bool missing = false;
    for (int c = 1; c <= k; c++) {
        if (beans[c].empty()) {
            missing = true;
            break;
        }
        vector<long long> ndp(m, INF);
        for (auto &b : beans[c]) {
            int w = b.first;
            long long co = b.second;
            for (int r = 0; r < m; r++) {
                if (dp[r] == INF) continue;
                int nr = (r + w) % m;
                if (dp[r] + co < ndp[nr]) ndp[nr] = dp[r] + co;
            }
        }
        dp = ndp;
    }

    vector<long long> D = dp;
    if (missing) fill(D.begin(), D.end(), INF);

    vector<long long> dist(m, INF);
    vector<char> done(m, false);
    dist[0] = 0;
    for (int iter = 0; iter < m; iter++) {
        int u = -1;
        long long best = INF;
        for (int i = 0; i < m; i++) {
            if (!done[i] && dist[i] < best) {
                best = dist[i];
                u = i;
            }
        }
        if (u == -1) break;
        done[u] = true;
        for (int d = 0; d < m; d++) {
            if (D[d] == INF) continue;
            int v = (u + d) % m;
            if (dist[u] + D[d] < dist[v]) dist[v] = dist[u] + D[d];
        }
    }

    for (int r = 0; r < m; r++) {
        if (dist[r] >= INF) printf("-1\n");
        else printf("%lld\n", dist[r]);
    }
    return 0;
}
// Time: O(nm + m^2), Memory: O(m)
