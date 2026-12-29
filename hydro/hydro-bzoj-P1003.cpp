#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    ll k;
    int e;
    if (!(cin >> n >> m >> k >> e)) return 0;
    const ll INF = (ll)4e18;
    vector<vector<ll>> w(m + 1, vector<ll>(m + 1, INF));
    for (int i = 1; i <= m; i++) w[i][i] = 0;
    for (int i = 0; i < e; i++) {
        int a, b; ll l;
        cin >> a >> b >> l;
        if (l < w[a][b]) { w[a][b] = l; w[b][a] = l; }
    }
    int d;
    cin >> d;
    vector<vector<char>> unavail(n + 1, vector<char>(m + 1, 0));
    for (int i = 0; i < d; i++) {
        int p, a, b;
        cin >> p >> a >> b;
        if (a > b) swap(a, b);
        for (int t = a; t <= b; t++) if (t >= 1 && t <= n && p >= 1 && p <= m) unavail[t][p] = 1;
    }
    vector<vector<ll>> cost(n + 1, vector<ll>(n + 1, INF));
    for (int l = 1; l <= n; l++) {
        vector<char> blocked(m + 1, 0);
        for (int r = l; r <= n; r++) {
            for (int p = 1; p <= m; p++) if (unavail[r][p]) blocked[p] = 1;
            // Floyd on allowed docks
            vector<vector<ll>> dist = w;
            for (int p = 1; p <= m; p++) {
                if (!blocked[p]) continue;
                for (int x = 1; x <= m; x++) { dist[p][x] = INF; dist[x][p] = INF; }
            }
            for (int t = 1; t <= m; t++) {
                if (blocked[t]) continue;
                for (int i = 1; i <= m; i++) {
                    if (dist[i][t] >= INF) continue;
                    for (int j = 1; j <= m; j++) {
                        if (dist[t][j] >= INF) continue;
                        if (dist[i][t] + dist[t][j] < dist[i][j]) dist[i][j] = dist[i][t] + dist[t][j];
                    }
                }
            }
            if (!blocked[1] && !blocked[m]) cost[l][r] = dist[1][m];
        }
    }
    vector<ll> dp(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            if (cost[j][i] >= INF) continue;
            ll add = cost[j][i] * (ll)(i - j + 1) + (j == 1 ? 0 : k);
            if (dp[j - 1] + add < dp[i]) dp[i] = dp[j - 1] + add;
        }
    }
    cout << dp[n] << "\n";
    return 0;
}
