#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll BIG = (ll)1e18;
const int mx = 305;

int N, K;
ll dp1[5][mx];
ll dpN[5][mx];
ll dpBet[3][mx][mx];

void init() {
    for (int j = 0; j <= 4; ++j)
        for (int i = 1; i <= N; ++i) dp1[j][i] = dpN[j][i] = BIG;
    for (int k = 0; k <= 2; ++k)
        for (int i = 1; i <= N; ++i)
            for (int j = 1; j <= N; ++j) dpBet[k][i][j] = BIG;
    dp1[0][1] = 0;
    dpN[0][N] = 0;
    for (int i = 1; i <= N; ++i) dpBet[0][i][i] = 0;
}

void updEdge(int a, int b, ll w) {
    dpBet[1][a][b] = min(dpBet[1][a][b], w);
    for (int i = 1; i <= N; ++i) {
        dpBet[2][a][i] = min(dpBet[2][a][i], w + dpBet[1][b][i]);
        dpBet[2][i][b] = min(dpBet[2][i][b], dpBet[1][i][a] + w);
    }

    for (int k = 1; k <= 4; ++k) {
        dp1[k][b] = min(dp1[k][b], dp1[k-1][a] + w);
        for (int v = 1; v <= N; ++v) {
            if (k >= 2)
                dp1[k][v] = min(dp1[k][v], dp1[k-2][a] + w + dpBet[1][b][v]);
            if (k >= 3)
                dp1[k][v] = min(dp1[k][v], dp1[k-3][a] + w + dpBet[2][b][v]);
        }
        if (k == 4 && a == 1) {
            for (int i = 1; i <= N; ++i)
                for (int j = 1; j <= N; ++j)
                    dp1[k][j] = min(dp1[k][j], w + dpBet[1][b][i] + dpBet[2][i][j]);
        }
    }

    for (int k = 1; k <= 4; ++k) {
        dpN[k][a] = min(dpN[k][a], dpN[k-1][b] + w);
        for (int v = 1; v <= N; ++v) {
            if (k >= 2)
                dpN[k][v] = min(dpN[k][v], dpN[k-2][b] + w + dpBet[1][v][a]);
            if (k >= 3)
                dpN[k][v] = min(dpN[k][v], dpN[k-3][b] + w + dpBet[2][v][a]);
        }
        if (k == 4 && b == N) {
            for (int i = 1; i <= N; ++i)
                for (int j = 1; j <= N; ++j)
                    dpN[k][i] = min(dpN[k][i], w + dpBet[1][j][a] + dpBet[2][i][j]);
        }
    }
}

ll queryPath() {
    int f = K / 2;
    int g = K - f;
    ll ans = BIG;
    for (int i = 1; i <= N; ++i)
        ans = min(ans, dp1[f][i] + dpN[g][i]);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> K;
    vector<vector<ll>> w(mx, vector<ll>(mx));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= N; ++j) cin >> w[i][j];

    int E = N * N;
    vector<pair<int,int>> ed(E);
    for (int t = 0; t < E; ++t) cin >> ed[t].first >> ed[t].second;
    reverse(ed.begin(), ed.end());

    init();
    vector<ll> anses;
    for (auto &e : ed) {
        ll res = queryPath();
        anses.push_back(res >= BIG ? -1 : res);
        updEdge(e.first, e.second, w[e.first][e.second]);
    }
    reverse(anses.begin(), anses.end());
    for (ll x : anses) cout << x << '\n';
    return 0;
}
// Time: O(N^3), Memory: O(N^2)
