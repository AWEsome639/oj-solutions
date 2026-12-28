#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll gcdll(ll a, ll b) {
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

ll lcmll(ll a, ll b) {
    return a / gcdll(a, b) * b;
}

struct PairInfo {
    ll L;
    vector<ll> offsets;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        if (n == 0) break;
        vector<vector<int>> routes(n);
        for (int i = 0; i < n; ++i) {
            int s;
            cin >> s;
            routes[i].resize(s);
            for (int j = 0; j < s; ++j) cin >> routes[i][j];
        }

        vector<vector<PairInfo>> pairInfo(n, vector<PairInfo>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int si = (int)routes[i].size();
                int sj = (int)routes[j].size();
                ll g = gcdll(si, sj);
                ll L = lcmll(si, sj);
                vector<ll> offs;
                for (int ri = 0; ri < si; ++ri) {
                    for (int rj = 0; rj < sj; ++rj) {
                        if (routes[i][ri] == routes[j][rj]) {
                            if ((ri - rj) % g == 0) {
                                // solve t = ri (mod si), t = rj (mod sj) via CRT
                                ll si1 = si / g, sj1 = sj / g;
                                ll rhs = (rj - ri) / g;
                                ll inv = 0;
                                if (sj1 == 1) {
                                    inv = 0;
                                } else {
                                    for (ll x = 1; x < sj1; ++x) {
                                        if ((si1 * x) % sj1 == 1) { inv = x; break; }
                                    }
                                }
                                ll k = ((rhs % sj1 + sj1) % sj1) * inv % sj1;
                                ll t0 = (ri + (ll)si * k) % L;
                                offs.push_back(t0);
                            }
                        }
                    }
                }
                sort(offs.begin(), offs.end());
                offs.erase(unique(offs.begin(), offs.end()), offs.end());
                pairInfo[i][j] = {L, offs};
                pairInfo[j][i] = {L, offs};
            }
        }

        const ll INF = (ll)1e18;
        vector<vector<ll>> dist(n, vector<ll>(n, INF));
        for (int src = 0; src < n; ++src) {
            dist[src][src] = 0;
            vector<bool> used(n, false);
            for (int iter = 0; iter < n; ++iter) {
                int u = -1;
                ll best = INF;
                for (int k = 0; k < n; ++k) {
                    if (!used[k] && dist[src][k] < best) {
                        best = dist[src][k];
                        u = k;
                    }
                }
                if (u == -1) break;
                used[u] = true;
                for (int v = 0; v < n; ++v) {
                    if (v == u) continue;
                    const PairInfo &pi = pairInfo[u][v];
                    if (pi.offsets.empty()) continue;
                    ll L = pi.L;
                    ll t = dist[src][u];
                    ll phase = t % L;
                    auto it = lower_bound(pi.offsets.begin(), pi.offsets.end(), phase);
                    ll meet;
                    if (it != pi.offsets.end()) {
                        meet = t - phase + (*it);
                    } else {
                        meet = t - phase + L + pi.offsets[0];
                    }
                    if (meet < dist[src][v]) {
                        dist[src][v] = meet;
                    }
                }
            }
        }

        bool never = false;
        ll ans = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dist[i][j] == INF) {
                    never = true;
                    break;
                }
                ans = max(ans, dist[i][j]);
            }
            if (never) break;
        }

        if (never) cout << "NEVER\n";
        else cout << ans << "\n";
    }

    return 0;
}
