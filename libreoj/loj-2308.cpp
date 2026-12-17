#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

static const ll INF = (ll)4e18;

int N, M, K;
ll T[105][105];
ll bestTrade[105][105];
i128 W[105][105];
i128 distv[105];

bool check(ll x) {
    int n1 = N + 1;
    for (int i = 1; i <= N; ++i)
        for (int k = 1; k <= N; ++k) {
            if (i == k || T[i][k] >= INF) { W[i][k] = 0; continue; }
            ll pr = bestTrade[i][k];
            if (pr < 0) pr = 0;
            i128 w = (i128)pr - (i128)x * (i128)T[i][k];
            W[i][k] = w * (i128)n1 + 1;
        }
    for (int i = 1; i <= N; ++i) distv[i] = 0;
    for (int round = 1; round <= N; ++round) {
        bool updated = false;
        for (int i = 1; i <= N; ++i) {
            for (int k = 1; k <= N; ++k) {
                if (i == k || T[i][k] >= INF) continue;
                i128 cand = distv[i] + W[i][k];
                if (cand > distv[k]) { distv[k] = cand; updated = true; }
            }
        }
        if (!updated) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> M >> K)) return 0;
    vector<vector<ll>> buy(N + 1, vector<ll>(K + 1, -1));
    vector<vector<ll>> sell(N + 1, vector<ll>(K + 1, -1));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= K; ++j)
            cin >> buy[i][j] >> sell[i][j];
    for (int i = 1; i <= N; ++i) {
        for (int k = 1; k <= N; ++k) T[i][k] = INF;
        T[i][i] = 0;
    }
    for (int i = 0; i < M; ++i) {
        int u, v; ll t;
        cin >> u >> v >> t;
        if (t < T[u][v]) T[u][v] = t;
    }
    for (int mid = 1; mid <= N; ++mid)
        for (int i = 1; i <= N; ++i) {
            if (T[i][mid] >= INF) continue;
            for (int k = 1; k <= N; ++k) {
                if (T[mid][k] >= INF) continue;
                ll nd = T[i][mid] + T[mid][k];
                if (nd < T[i][k]) T[i][k] = nd;
            }
        }
    for (int i = 1; i <= N; ++i)
        for (int k = 1; k <= N; ++k) {
            bestTrade[i][k] = -INF;
            for (int j = 1; j <= K; ++j) {
                if (buy[i][j] != -1 && sell[k][j] != -1) {
                    ll profit = sell[k][j] - buy[i][j];
                    if (profit > bestTrade[i][k]) bestTrade[i][k] = profit;
                }
            }
        }
    ll lo = 0, hi = 1000000000LL;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (check(mid)) lo = mid; else hi = mid - 1;
    }
    cout << lo << '\n';
    return 0;
}
